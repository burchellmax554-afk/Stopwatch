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


// Mode Switch Stuff
static OS_MUTEX appLapReqKey;
static TC_TIMER_MODE_T mode = CLEAR;
INT32U appLapReq;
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
    TCCounterInit();

    OSMutexCreate(&appLapReqKey, "Lap Request Mutex", &os_err); // Mutex creation
    assert(os_err == OS_ERR_NONE);  // Ensure that mutex is created without errors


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
* Outputs a value to the timer based on its mode
*****************************************************************************************/
static void appTaskTimerOut(void *p_arg){
	INT32U timer_val = 0;
    OS_ERR os_err;
    INT32U appLapReqCopy = 0;
    (void)p_arg;

    BIOPutStrg("\r00:00.00");


    while(1) {

        DB2_TURN_ON();                         /* Turn off debug bit while waiting */
        timer_val = TCCountPend(0, &os_err);  // Wait for the counter and get the value
        assert(os_err == OS_ERR_NONE);
        DB2_TURN_OFF();                          /* Turn on debug bit while ready/running*/

        OSMutexPend(&appLapReqKey, 0, OS_OPT_PEND_BLOCKING, (CPU_TS *)0, &os_err);
        assert(os_err == OS_ERR_NONE);

        appLapReqCopy = appLapReq;
        appLapReq = 0;

        OSMutexPost(&appLapReqKey, OS_OPT_POST_NONE, &os_err);
        assert(os_err == OS_ERR_NONE);

        INT32U min = timer_val / 6000;
        INT32U sec = (timer_val / 100) % 60;
        INT32U ms = timer_val % 100;

        if (appLapReqCopy > 0){
        	BIOPutStrg("\rLap time: ");
        	BIOOutDecWord (appLapReqCopy / 6000, 2, BIO_OD_MODE_LZ);
        	BIOPutStrg(":");
        	BIOOutDecWord ((appLapReqCopy / 100) % 60, 2, BIO_OD_MODE_LZ);
        	BIOPutStrg(".");
        	BIOOutDecWord (appLapReqCopy % 100, 2, BIO_OD_MODE_LZ);
        	appLapReqCopy = 0; //Reset lap time
        	BIOPutStrg("\r\n");
        }else{
        	//Shouldn't ever reach
        }

        BIOPutStrg("\r");

        if(mode == CLEAR){
        	BIOPutStrg("00:00.00");
        }else{
        	BIOOutDecWord (min, 2, BIO_OD_MODE_LZ);
        	BIOPutStrg(":");
        	BIOOutDecWord (sec, 2, BIO_OD_MODE_LZ);
        	BIOPutStrg(".");
        	BIOOutDecWord (ms, 2, BIO_OD_MODE_LZ);
        }
        if (min == 99 && sec == 59 && ms == 99){
        	BIOPutStrg("\r\nTimer Limit Reached"); // Avoid overwriting lap time
        	while (1){
        		// Do nothing, just stop anything else from happening
        	}
        }
    }
}

/*****************************************************************************************
* TASK #2
* Renamed to appTaskTimerControl
* Deals with mode switching
*****************************************************************************************/
static void appTaskTimerControl(void *p_arg){
    OS_ERR os_err;
    INT32U sw_in = 0;
    INT32U appLapReqCopy = 0;
    (void)p_arg;

    TCCountCtrl(CLEAR); // Default to clear mode

    while(1) {
        DB3_TURN_OFF();                          /* Turn off debug bit while waiting     */
        DB0_TURN_OFF(); // Turn off debug bit 0
        sw_in = SwPend(0, &os_err);
        assert(os_err == OS_ERR_NONE);
        DB3_TURN_ON();                           /* Turn on debug bit while ready/running*/
        DB0_TURN_ON(); // Turn on debug bit 0


        /* Handle switch presses: */
        if (GPIO_PIN(SW2_BIT) & sw_in) {       /* SW2 for Mode Switching */
            switch(mode) {
                case CLEAR:
                    mode = COUNT;            /* Switch to COUNT mode */
                    break;
                case COUNT:
                    mode = HOLD;            /* Switch to HOLD mode */
                    break;
                case HOLD:
                    mode = CLEAR;           /* Switch to CLEAR mode */
                    TCCountCtrl(CLEAR);      /* Start counting */
                    BIOPutStrg("\r00:00.00");
                    break;
                default:
                    BIOPutStrg("Invalid Mode!");
                    while (1){
                    	// Shouldn't ever reach here, but good for debugging
                    }
            }
            TCCountCtrl(mode);      /* Start counting */
        }
        if ((mode == COUNT) && (GPIO_PIN(SW3_BIT) & sw_in )) {/* SW3 for Lap Time Recording */
        	OSMutexPend(&appLapReqKey, 0, OS_OPT_PEND_BLOCKING, (CPU_TS *)0, &os_err);
        	assert(os_err == OS_ERR_NONE);

        	appLapReqCopy = TCCountPend(0, &os_err);
        	assert(os_err == OS_ERR_NONE);

        	appLapReq = appLapReqCopy;

            OSMutexPost(&appLapReqKey, OS_OPT_POST_NONE, &os_err);
        	assert(os_err == OS_ERR_NONE);
        	}
        }
    }
