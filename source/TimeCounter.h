#ifndef TIMECounter_H
#define TIMECounter_H

#include "MCUType.h"
#include "os.h"
#include "FRDM_MCXN947ClkCfg.h"
#include "FRDM_MCXN947_GPIO.h"
#include "CsOS_SW.h"
#include "BasicIO.h"
#include "app_cfg.h"

// Function Prototypes
void TCCounterInit(void);
typedef enum { COUNT, HOLD, CLEAR } TC_TIMER_MODE_T;
void TCCountCtrl(TC_TIMER_MODE_T mode);
INT32U TCCountPend(OS_TICK tout, OS_ERR *os_err);
void LPTMR0_IRQHandler(void);


#endif // TIMECounter_H

