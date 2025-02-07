#include "TimeCounter.h"
#include "MCUType.h"
#include "os.h"
#include "FRDM_MCXN947_GPIO.h"
#include "BasicIO.h"

typedef struct {
    INT32U counter;
    OS_SEM flag;
} TC_CNT_BUFFER_T;

static TC_CNT_BUFFER_T tcCntBuffer;  // Global counter buffer

void TCCounterInit(void) { // I know from test everything is intitallized
	OS_ERR os_err;

	OSSemCreate(&(tcCntBuffer.flag), "Time Counter Semaphore", 0, &os_err);
	assert (os_err == OS_ERR_NONE);

	SYSCON->CLOCK_CTRL |= SYSCON_CLOCK_CTRL_CLKIN_ENA_FM_USBH_LPT(1); //System clock enable
	LPTMR0->CSR = LPTMR_CSR_TEN(0); // Disable timer
	LPTMR0->PSR = LPTMR_PSR_PCS(3)|LPTMR_PSR_PBYP(1); // Bypass prescaler
	LPTMR0->CMR = LPTMR_CMR_COMPARE(240000-1); // Set the compare value
	LPTMR0->CSR = LPTMR_CSR_TCF(1); // Clear flag and register
	NVIC_ClearPendingIRQ(LPTMR0_IRQn); // Enable NVIC
	NVIC_EnableIRQ(LPTMR0_IRQn); // Enable NVIC
	LPTMR0->CSR |= LPTMR_CSR_TEN(1); // Enable the timer
	LPTMR0->CSR |= LPTMR_CSR_TIE(1); // Enable interrupt on timer compare match
}

INT32U TCCountPend(OS_TICK tout, OS_ERR *os_err) {
	OSSemPend(&(tcCntBuffer.flag), tout, OS_OPT_PEND_BLOCKING, (CPU_TS *)0, os_err);
	assert (*os_err == OS_ERR_NONE);
	return (tcCntBuffer.counter);

}

void TCCountCtrl(TC_TIMER_MODE_T mode) {
    if (mode == CLEAR){
    	LPTMR0->CSR &= ~LPTMR_CSR_TIE(1); // Disable the timer
    	tcCntBuffer.counter = 0;
    }
    else if (mode==HOLD){
    	    	LPTMR0->CSR &= ~LPTMR_CSR_TIE(1); // Disable the timer
    }
    else if (mode==COUNT){
    	LPTMR0->CSR |= LPTMR_CSR_TIE(1); // Enable the timer
    }
    else{
    	BIOPutStrg("Something is WAY off"); // This should never be reached
    	while(1){
    		// Trap program from doing anything else
    	}
    }
}

void LPTMR0_IRQHandler(){
	OS_ERR os_err;
	OSIntEnter();
	DB1_TURN_OFF();
	LPTMR0->CSR |= LPTMR_CSR_TCF(1);
	tcCntBuffer.counter++;
	OSSemPost(&(tcCntBuffer.flag), OS_OPT_POST_1, &os_err);
	assert (os_err == OS_ERR_NONE);
	DB1_TURN_ON();
	OSIntExit();
}


