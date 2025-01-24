#ifndef TIMECOUNTER_H
#define TIMECOUNTER_H

#include "os.h"

typedef enum {COUNT, HOLD, CLEAR} TC_TIMER_MODE_T;

void TCCounterInit(void);              // Initialize the counter and interrupt
INT32U TCCountPend(OS_TICK tout, OS_ERR *os_err);  // Synchronous buffer to signal count changes
void TCCounterCtrl(TC_TIMER_MODE_T mode);  // Control the counter (start/stop/clear)

#endif /* TIMECOUNTER_H */
