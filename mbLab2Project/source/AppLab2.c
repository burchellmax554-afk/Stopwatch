/*****************************************************************************************
* A simple demo program for uCOS-III. In this case it uses Cesium3 (CsOS) RTOS - The
* most recent version of uCOS.
* It tests multitasking, the timer, and task semaphores.
* This version is written for the MCXN947FRDM board.
* If CsOS is working the green LED should toggle every 100ms and the red LED
* should toggle every 1 second. SW2 can be used to mask off one of the LEDs.
* Version 2024.2
* 10/06/2024, Max Burchell
*
* * //<<< Changed name to AppLab2
* //<<< git repo now has folder mbLab2Project 
*
*****************************************************************************************/

// Include necessary header files
#include "MCUType.h"                /* Defines MCU-specific data types */
#include "os.h"                      /* uC/OS-III header for RTOS functions */
#include "FRDM_MCXN947ClkCfg.h"      /* Board-specific clock configuration */
#include "FRDM_MCXN947_GPIO.h"       /* Board-specific GPIO functions */
#include "CsOS_SW.h"                 /* Switch handling functions */
#include "BasicIO.h"                 /* Basic IO functions for console output */
#include "app_cfg.h"                 /* Application configuration */
#include "TimeCounter.h"             /* Timer counter functions */

/*****************************************************************************************
* <<< New definitions to better fit with lab 2
*****************************************************************************************/
#define APP_CFG_TASK_TIMER_OUT_STK_SIZE APP_CFG_TASK1_STK_SIZE /*Define variable names to better match lab2 over lab 1*/
#define APP_CFG_TASK_TIMER_CTRL_STK_SIZE APP_CFG_TASK3_STK_SIZE /*Define variable names to better match lab 2 over lab 1*/
#define APP_CFG_TASK_TIMER_OUT_PRIO APP_CFG_TASK1_PRIO /*Define variable names to better match lab 2 over lab 1*/
#define APP_CFG_TASK_TIMER_CTRL_PRIO APP_CFG_TASK3_PRIO /*Define variable names to better match lab 2 over lab 1*/
/*****************************************************************************************
* Allocate task control blocks for different tasks.
*****************************************************************************************/
static OS_TCB appTaskStartTCB;           /* Task Control Block for the start task */
static OS_TCB appTaskTimerOutTCB;        /* Task Control Block for timer output task */
static OS_TCB appTaskTimerControlTCB;    /* Task Control Block for timer control task */

/*****************************************************************************************
* Allocate stack space for each task.
*****************************************************************************************/
static CPU_STK appTaskStartStk[APP_CFG_TASK_START_STK_SIZE];        /* <<< Stack for start task with better name */
static CPU_STK appTaskTimerOutStk[APP_CFG_TASK_TIMER_OUT_STK_SIZE]; /* <<< Stack for timer output task with better name*/
static CPU_STK appTaskTimerControlStk[APP_CFG_TASK_TIMER_CTRL_STK_SIZE]; /* <<< Stack for timer control task with better name*/

/*****************************************************************************************
* Task Function Prototypes.
*   These tasks are private within this module and are declared here.
*****************************************************************************************/
static void appStartTask(void *p_arg);         /* Start task function prototype */
static void appTaskTimerOut(void *p_arg);      /* Timer output task function prototype */
static void appTaskTimerControl(void *p_arg);  /* Timer control task function prototype */

// Mode switching related variables
OS_MUTEX appLapReqKey;    /* Mutex for lap request synchronization */
static TC_TIMER_MODE_T mode = CLEAR; /* Initial mode is CLEAR */
INT32U appLapReq; /* Lap time request variable */

/*****************************************************************************************
* main()
*****************************************************************************************/
void main(void) {
    OS_ERR os_err;

    /* Initialize the clock for the board */
    FRDM_MCXN947InitBootClock();

    /* Set up Basic IO for console communication at 115200 baud */
    BIOOpen(BIO_BIT_RATE_115200);

    /* Disable all interrupts at the start (OS will manage interrupts later) */
    CPU_IntDis();

    /* Initialize uC/OS-III */
    OSInit(&os_err);
    assert(os_err == OS_ERR_NONE);  /* Ensure OS initialization is successful */

    /* Create the start task (first task to run) */
    OSTaskCreate(&appTaskStartTCB,
                 "Start Task",
                 appStartTask,
                 (void *) 0,
                 APP_CFG_TASK_START_PRIO,
                 &appTaskStartStk[0],
                 (APP_CFG_TASK_START_STK_SIZE / 10u),
                 APP_CFG_TASK_START_STK_SIZE,
                 0,
                 0,
                 (void *) 0,
                 (OS_OPT_TASK_NONE),
                 &os_err);
    assert(os_err == OS_ERR_NONE); /* Ensure task creation is successful */

    /* Start multitasking and give control to uC/OS-III */
    OSStart(&os_err);
    assert(0);  /* The program should never reach this point */
}

/*****************************************************************************************
* STARTUP TASK
* This task runs once and performs initialization tasks before creating other tasks.
*****************************************************************************************/
static void appStartTask(void *p_arg) {
    OS_ERR os_err;

    (void)p_arg;  /* Avoid unused parameter warning */

    /* Initialize system tick for OS and calculate CPU usage statistics */
    OS_CPU_SysTickInitFreq(SystemCoreClock);
    OSStatTaskCPUUsageInit(&os_err);

    /* Initialize LEDs, Debug bits, and switches */
    GpioLEDGREENInit();
    GpioLEDREDInit();
    GpioDBugBitsInit();
    SwInit();
    TCCounterInit();

    /* Create a mutex to synchronize lap requests */
    OSMutexCreate(&appLapReqKey, "Lap Request Mutex", &os_err);
    assert(os_err == OS_ERR_NONE);  /* Ensure mutex creation is successful */

    /* Create the timer output task */
    OSTaskCreate(&appTaskTimerOutTCB,
                 "App Task TimerOut",
                 appTaskTimerOut,
                 (void *) 0,
                 APP_CFG_TASK_TIMER_OUT_PRIO,
                 &appTaskTimerOutStk[0],
                 (APP_CFG_TASK_TIMER_OUT_STK_SIZE / 10u),
                 APP_CFG_TASK_TIMER_OUT_STK_SIZE,
                 0,
                 0,
                 (void *) 0,
                 (OS_OPT_TASK_NONE),
                 &os_err);
    assert(os_err == OS_ERR_NONE); /* Ensure task creation is successful */

    /* Create the timer control task */
    OSTaskCreate(&appTaskTimerControlTCB,
                 "App Task TimerControl",
                 appTaskTimerControl,
                 (void *) 0,
                 APP_CFG_TASK_TIMER_CTRL_PRIO,
                 &appTaskTimerControlStk[0],
                 (APP_CFG_TASK_TIMER_CTRL_STK_SIZE / 10u),
                 APP_CFG_TASK_TIMER_CTRL_STK_SIZE,
                 0,
                 0,
                 (void *) 0,
                 (OS_OPT_TASK_NONE),
                 &os_err);
    assert(os_err == OS_ERR_NONE); /* Ensure task creation is successful */

    /* Delete the start task as it is no longer needed */
    OSTaskDel((OS_TCB *)0, &os_err);
    assert(os_err == OS_ERR_NONE);
}

/*****************************************************************************************
* TASK #1 - Timer Output Task
* This task outputs the current timer value to the console.
*****************************************************************************************/
static void appTaskTimerOut(void *p_arg) {
    INT32U timer_val = 0;
    OS_ERR os_err;
    INT32U appLapReqCopy = 0;

    (void)p_arg;  /* Avoid unused parameter warning */

    BIOPutStrg("\r00:00.00");  /* Initial time output */

    while(1) {
        DB2_TURN_ON();  /* Turn off debug bit while waiting for timer value */
        timer_val = TCCountPend(0, &os_err);  /* Wait for the timer value from the counter */
        assert(os_err == OS_ERR_NONE);
        DB2_TURN_OFF();  /* Turn on debug bit once timer value is ready */

        /* Synchronize access to the lap request using a mutex */
        OSMutexPend(&appLapReqKey, 0, OS_OPT_PEND_BLOCKING, (CPU_TS *)0, &os_err);
        assert(os_err == OS_ERR_NONE);

        appLapReqCopy = appLapReq;  /* Store current lap request value */
        appLapReq = 0;  /* Reset lap request after storing */
        OSMutexPost(&appLapReqKey, OS_OPT_POST_NONE, &os_err);
        assert(os_err == OS_ERR_NONE);

        /* Convert timer value to minutes, seconds, and milliseconds */
        INT32U min = timer_val / 6000;
        INT32U sec = (timer_val / 100) % 60;
        INT32U ms = timer_val % 100;

        /* If there's a lap time request, output the lap time */
        if (appLapReqCopy > 0){
            BIOPutStrg("\rL: ");  /* <<< Changed to 'L:' as requested */
            BIOOutDecWord(appLapReqCopy / 6000, 2, BIO_OD_MODE_LZ);
            BIOPutStrg(":");
            BIOOutDecWord((appLapReqCopy / 100) % 60, 2, BIO_OD_MODE_LZ);
            BIOPutStrg(".");
            BIOOutDecWord(appLapReqCopy % 100, 2, BIO_OD_MODE_LZ);
            appLapReqCopy = 0;  /* Reset lap time after output */
            BIOPutStrg("\r\n");
        } else {
            /* This shouldn't ever be reached */
        }

        BIOPutStrg("\r");

        /* Output the current time in minutes, seconds, and 1/100 seconds */
        if(mode == CLEAR){
            BIOPutStrg("00:00.00");
        } else {
            BIOOutDecWord(min, 2, BIO_OD_MODE_LZ);
            BIOPutStrg(":");
            BIOOutDecWord(sec, 2, BIO_OD_MODE_LZ);
            BIOPutStrg(".");
            BIOOutDecWord(ms, 2, BIO_OD_MODE_LZ);
        }

        /* <<< Removed the timer limit functionality */
    }
}

/*****************************************************************************************
* TASK #2 - Timer Control Task
* This task handles mode switching and lap time recording.
*****************************************************************************************/
static void appTaskTimerControl(void *p_arg) {
    OS_ERR os_err;
    INT32U sw_in = 0;
    INT32U appLapReqCopy = 0;

    (void)p_arg;  /* Avoid unused parameter warning */

    /* Set initial mode to CLEAR */
    TCCountCtrl(CLEAR);

    while(1) {
        DB3_TURN_OFF();  /* Turn off debug bit 3 */
        /* <<< Removed DB0 functions here*/
        sw_in = SwPend(0, &os_err);  /* Wait for switch input */
        assert(os_err == OS_ERR_NONE);
        DB3_TURN_ON();  /* Turn on debug bit 3 */

        /* Handle switch presses: */
        if (GPIO_PIN(SW2_BIT) & sw_in) {  /* SW2 for Mode Switching */
            switch(mode) {
                case CLEAR:
                    mode = COUNT;  /* Switch to COUNT mode */
                    break;
                case COUNT:
                    mode = HOLD;  /* Switch to HOLD mode */
                    break;
                case HOLD:
                    mode = CLEAR;  /* Switch to CLEAR mode */
                    TCCountCtrl(CLEAR);  /* Reset the timer */
                    BIOPutStrg("\r00:00.00");
                    break;
                default:
                    BIOPutStrg("Invalid Mode!");
                    break; /* <<< No more while loop here */
            }
            TCCountCtrl(mode);  /* Start or stop counting based on the current mode */
        }

        /* Handle lap time recording with SW3 */
        if ((mode == COUNT) && (GPIO_PIN(SW3_BIT) & sw_in )) {  /* SW3 for Lap Time Recording */
            OSMutexPend(&appLapReqKey, 0, OS_OPT_PEND_BLOCKING, (CPU_TS *)0, &os_err);
            assert(os_err == OS_ERR_NONE);

            appLapReqCopy = TCCountPend(0, &os_err);  /* Get the current timer value for lap */
            assert(os_err == OS_ERR_NONE);

            appLapReq = appLapReqCopy;  /* Store the lap time request */
            OSMutexPost(&appLapReqKey, OS_OPT_POST_NONE, &os_err);
            assert(os_err == OS_ERR_NONE);
        }
    }
}
