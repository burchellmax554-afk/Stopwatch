/*****************************************************************************************
* A simple demo program for uCOS-III. In this case it uses Cesium3 (CsOS) RTOS - The
* most recent version of uCOS.
* It tests multitasking, the timer, and task semaphores.
* This version is written for the MCXN947FRDM board.
* If CsOS is working the green LED should toggle every 100ms and the red LED
* should toggle every 1 second. SW2 can be used to mask off one of the LEDs.
* Version 2024.2
* 10/06/2024, Max Burchell
*****************************************************************************************/
// EECE444 Lab 2
#include "MCUType.h"
#include "os.h"
#include "FRDM_MCXN947ClkCfg.h"
#include "FRDM_MCXN947_GPIO.h"
#include "CsOS_SW.h"
#include "BasicIO.h"
#include "app_cfg.h"
#include "TimeCounter.h"


/*****************************************************************************************
* Allocate task control blocks
*****************************************************************************************/
static OS_TCB appTaskStartTCB;
static OS_TCB appTaskTimerOutTCB;
static OS_TCB appTaskTimerControlTCB;

/*****************************************************************************************
* Allocate task stack space.
*****************************************************************************************/
static CPU_STK appTaskStartStk[APP_CFG_TASK_START_STK_SIZE];
static CPU_STK appTaskTimerOutStk[APP_CFG_TASK1_STK_SIZE];
static CPU_STK appTaskTimerControlStk[APP_CFG_TASK3_STK_SIZE];

/*****************************************************************************************
* Task Function Prototypes.
*   - Private if in the same module as startup task. Otherwise public.
*****************************************************************************************/
static void  appStartTask(void *p_arg);
static void  appTaskTimerOut(void *p_arg);
static void  appTaskTimerControl(void *p_arg);

/*****************************************************************************************
* Variables used for timestamp analysis. Made global for the Global Variable view in
* MCUX. Can be removed if you are not using these for debugging.
*****************************************************************************************/
static CPU_TS cycCnt;
static CPU_TS cycCntDiff;

/*****************************************************************************************
* main()
*****************************************************************************************/
void main(void) {

    OS_ERR  os_err;

    FRDM_MCXN947InitBootClock();
    BIOOpen(BIO_BIT_RATE_115200);	//Startup BasicIO for asserts

    CPU_IntDis();               /* Disable all interrupts, OS will enable them  */

    OSInit(&os_err);                    /* Initialize uC/OS-III                         */
    assert(os_err == OS_ERR_NONE);

    OSTaskCreate(&appTaskStartTCB,                  /* Address of TCB assigned to task */
                 "Start Task",                      /* Name you want to give the task */
                 appStartTask,                      /* Address of the task itself */
                 (void *) 0,                        /* p_arg is not used so null ptr */
                 APP_CFG_TASK_START_PRIO,           /* Priority you assign to the task */
                 &appTaskStartStk[0],               /* Base address of task�s stack */
                 (APP_CFG_TASK_START_STK_SIZE/10u), /* Watermark limit for stack growth */
                 APP_CFG_TASK_START_STK_SIZE,       /* Stack size */
                 0,                                 /* Size of task message queue */
                 0,                                 /* Time quanta for round robin */
                 (void *) 0,                        /* Extension pointer is not used */
                 (OS_OPT_TASK_NONE),                /* Options */
                 &os_err);                          /* Ptr to error code destination */

    assert(os_err == OS_ERR_NONE);

    OSStart(&os_err);               /*Start multitasking(i.e. give control to uC/OS)    */
    assert(0);						/*Should never get here */
}

/*****************************************************************************************
* STARTUP TASK
* This should run once and be deleted. Could restart everything by creating.
*****************************************************************************************/
static void appStartTask(void *p_arg) {

    OS_ERR os_err;

    (void)p_arg;                        /* Avoid compiler warning for unused variable   */

    OS_CPU_SysTickInitFreq(SystemCoreClock);
    OSStatTaskCPUUsageInit(&os_err);
    GpioLEDGREENInit();
    GpioLEDREDInit();
    GpioDBugBitsInit();
    SwInit();



    OSTaskCreate(&appTaskTimerOutTCB,                  /* Create Task TimerOut                    */
                "App Task TimerOut",
                appTaskTimerOut,
                (void *) 0,
                APP_CFG_TASK1_PRIO,
                &appTaskTimerOutStk[0],
                (APP_CFG_TASK1_STK_SIZE / 10u),
                APP_CFG_TASK1_STK_SIZE,
                0,
                0,
                (void *) 0,
                (OS_OPT_TASK_NONE),
                &os_err);
    assert(os_err == OS_ERR_NONE);

    OSTaskCreate(&appTaskTimerControlTCB,    /* Create Task TimerControl                    */
                "App Task TimerControl",
                appTaskTimerControl,
                (void *) 0,
                APP_CFG_TASK3_PRIO,
                &appTaskTimerControlStk[0],
                (APP_CFG_TASK3_STK_SIZE / 10u),
                APP_CFG_TASK3_STK_SIZE,
                0,
                0,
                (void *) 0,
                (OS_OPT_TASK_NONE),
                &os_err);
    assert(os_err == OS_ERR_NONE);

    OSTaskDel((OS_TCB *)0, &os_err); /* Delete start task */
    assert(os_err == OS_ERR_NONE);
}

/*****************************************************************************************
* TASK #1
* Renamed to appTaskTimerOut
* Uses OSTimeDelay to output the counter value every 10ms.
*****************************************************************************************/
static void appTaskTimerOut(void *p_arg){

    INT32U hundreth_s = 0;
    INT32U tenth_s = 0;
    INT32U s = 0;
    INT32U ten_s = 0;
    INT32U m = 0;
    INT32U ten_m = 0;

    OS_ERR os_err;
    (void)p_arg;

    while(1) {

        DB1_TURN_OFF();                         /* Turn off debug bit while waiting */
        INT32U timer_val = TCCountPend(0, &os_err);  // Wait for the counter and get the value
        assert(os_err == OS_ERR_NONE);
        DB1_TURN_ON();                          /* Turn on debug bit while ready/running*/

        ten_m=timer_val/60000;
        m=(timer_val%60000)/6000;
        ten_s=(m%6000)/1000;
        s=(ten_s%1000)/100;
        tenth_s=(s%100)/10;
        hundreth_s=(tenth_s%10);

        if (ten_m == 9 && m == 9 && ten_s == 5 && s == 9 && tenth_s == 9 && hundreth_s == 9) {
            BIOPutStrg("Timer limit reached\n");
            timer_val=0; // Reset timer
        }

        char time_str[2];  // Buffer to store the single char + null terminator

        time_str[0] = ten_m + '0';  // Convert 'ten_m' to a character
        time_str[1] = '\0';  // Null-terminate the string
        BIOPutStrg(time_str);  // Print the string

        time_str[0] = m + '0';  // Convert 'm' to a character
        time_str[1] = '\0';  // Null-terminate the string
        BIOPutStrg(time_str);  // Print the string

        BIOPutStrg(":");

        time_str[0] = ten_s + '0';  // Convert 'ten_s' to a character
        time_str[1] = '\0';  // Null-terminate the string
        BIOPutStrg(time_str);

        time_str[0] = s + '0';  // Convert 's' to a character
        time_str[1] = '\0';  // Null-terminate the string
        BIOPutStrg(time_str);

        BIOPutStrg(".");

        // Example for 'tenth_s' and 'hundreth_s':
        time_str[0] = tenth_s + '0';  // Convert 'tenth_s' to a character
        time_str[1] = '\0';  // Null-terminate the string
        BIOPutStrg(time_str);

        time_str[0] = hundreth_s + '0';  // Convert 'hundreth_s' to a character
        time_str[1] = '\0';  // Null-terminate the string
        BIOPutStrg(time_str);

        BIOOutCRLF();  // Line break

    }
}

/*****************************************************************************************
* TASK #2
* Renamed to appTaskTimerControl
*****************************************************************************************/
static void appTaskTimerControl(void *p_arg){

    OS_ERR os_err;

    (void)p_arg;

    while(1) {                                  /* wait for TaskTimerOut to signal semaphore  */

        DB2_TURN_OFF();                         /* Turn off debug bit while waiting     */
        OSTaskSemPend(0,                        /* No timeout                           */
                      OS_OPT_PEND_BLOCKING,     /* Block until posted                   */
                      &cycCnt,                  /* timestamp destination. Make NULL pointer if not using timestamp */
                      &os_err);
        assert(os_err == OS_ERR_NONE);

        //calculate the task switch time using timestamp. Remove if not using timestamps.
        cycCntDiff = CPU_TS32_to_uSec(OS_TS_GET() - cycCnt); //confirmed by measurement
        DB2_TURN_ON();                          /* Turn on debug bit while ready/running*/
    }
}


