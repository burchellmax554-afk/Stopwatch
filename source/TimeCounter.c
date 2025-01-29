#include "TimeCounter.h"
#include "MCUType.h"
#include "os.h"
#include "FRDM_MCXN947ClkCfg.h"
#include "FRDM_MCXN947_GPIO.h"
#include "CsOS_SW.h"
#include "BasicIO.h"
#include "app_cfg.h"
#include "MCXN947_cm33_core0.h"

void TCCounterInit(void) {
LPTMR0->CSR |= LPTMR_CSR_TEN(0); // Disable the timer
LPTMR0->PSR |=LPTMR_PSR_PBYP(1); // Bypass prescaler
LPTMR0->CMR |= LPT_CMR_COMPARE(239999); // Set the compare value
LPTMR0->CSR |= LPTMR_CSR_TEN(1); // Enable the timer
LPTMR0->CSR |= LPTMR_CSR_TIE(1); // Enable interrupt on timer compare match
}

INT32U TCCountPend(OS_TICK tout, OS_ERR *os_err) {
    OS_ERR os_err_local;

    // Pend on the semaphore to wait for the count to change


    // Return the current count
}

void TCCountCtrl(TC_TIMER_MODE_T mode) {
    // Handle timer control here

}




