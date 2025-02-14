/*****************************************************************************************
* 10/06/2024, Max Burchell
* This file is secondary, acting primarily as a way to control the timer. In addition, mode
* switches are mostly done here, in order to toggle the timer accordingly.
*****************************************************************************************/
#include "TimeCounter.h"  /* <<< Added missing header */
#include "MCUType.h"
#include "os.h"
#include "FRDM_MCXN947_GPIO.h"
#include "BasicIO.h"

/*****************************************************************************************
* Defines a struct that handles elements of the timer
*****************************************************************************************/
typedef struct {
    INT32U counter;
    OS_SEM flag;
} TC_CNT_BUFFER_T;

static TC_CNT_BUFFER_T tcCntBuffer;  /* Global counter buffer */


/*****************************************************************************************
* Initiallization
* This task sets up the clock to begin counting
*****************************************************************************************/
void TCCounterInit(void) { /* <<< Removed testing commentary */
	OS_ERR os_err;

	OSSemCreate(&(tcCntBuffer.flag), "Time Counter Semaphore", 0, &os_err);
	assert (os_err == OS_ERR_NONE);

	SYSCON->CLOCK_CTRL |= SYSCON_CLOCK_CTRL_CLKIN_ENA_FM_USBH_LPT(1); /* System clock enable */
	LPTMR0->CSR = LPTMR_CSR_TEN(0); /* Disable timer */
	LPTMR0->PSR = LPTMR_PSR_PCS(3) | LPTMR_PSR_PBYP(1); /* Bypass prescaler */
	LPTMR0->CMR = LPTMR_CMR_COMPARE(240000 - 1); /* Set the compare value */
	LPTMR0->CSR = LPTMR_CSR_TCF(1); /* Clear flag and register */
	NVIC_ClearPendingIRQ(LPTMR0_IRQn); /* Enable NVIC */
	NVIC_EnableIRQ(LPTMR0_IRQn); /* Enable NVIC */
	LPTMR0->CSR |= LPTMR_CSR_TEN(1); /* Enable the timer */
	LPTMR0->CSR |= LPTMR_CSR_TIE(1); /* Enable interrupt on timer compare match */
}
/*****************************************************************************************
* Pend time counter
*****************************************************************************************/
INT32U TCCountPend(OS_TICK tout, OS_ERR *os_err) { /* <<< Added missing header */
	OSSemPend(&(tcCntBuffer.flag), tout, OS_OPT_PEND_BLOCKING, (CPU_TS *)0, os_err);
	assert (*os_err == OS_ERR_NONE);
	return (tcCntBuffer.counter);
}

/*****************************************************************************************
* Count Control function
* This funtion switches between modes upon getting called, as changes the counter accordingly
*****************************************************************************************/
void TCCountCtrl(TC_TIMER_MODE_T mode) { /* <<< Added missing header */
    if (mode == CLEAR) {
    	LPTMR0->CSR &= ~LPTMR_CSR_TIE(1); /* Disable the timer */
    	tcCntBuffer.counter = 0;
    }
    else if (mode == HOLD) {
    	LPTMR0->CSR &= ~LPTMR_CSR_TIE(1); /* Disable the timer */
    }
    else if (mode == COUNT) {
    	LPTMR0->CSR |= LPTMR_CSR_TIE(1); /* Enable the timer */
    }
    else {
    	/* Do nothing */
    }
}

/*****************************************************************************************
* LPTMR0 Handler
* This function handles the compare flag
*****************************************************************************************/
void LPTMR0_IRQHandler(void) { /* <<< Added missing header */
	OS_ERR os_err;
	OSIntEnter();
	DB1_TURN_OFF();
	LPTMR0->CSR |= LPTMR_CSR_TCF(1); /*Clear the compare flag */
	tcCntBuffer.counter++;
	OSSemPost(&(tcCntBuffer.flag), OS_OPT_POST_1, &os_err);
	assert (os_err == OS_ERR_NONE);
	DB1_TURN_ON();
	OSIntExit();
}
