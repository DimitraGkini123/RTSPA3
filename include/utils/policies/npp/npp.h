#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

// Function to initialize the NPP protocol
void initNPP();

// non-preemptive protocol: lock function
BaseType_t NPPlock();

// non-preemptive protocol: unlock function
BaseType_t NPPunlock();