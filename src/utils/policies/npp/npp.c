#include "utils/policies/npp/npp.h"

// Definition of a global semaphore used by the NPP protocol
struct NPPSemaphore
{
    TaskHandle_t owner; // current owner of the semaphore
    UBaseType_t originalPriority; // original priority of the owner task
    SemaphoreHandle_t mutex; // mutex to protect access to the semaphore
};
struct NPPSemaphore nppSem;

// Function to initialize the NPP semaphore
void initNPP() {
    nppSem.owner = NULL;
    nppSem.originalPriority = 0;
    nppSem.mutex = xSemaphoreCreateMutex();
}

// non-preemptive protocol: lock function
BaseType_t NPPlock() {
    // TODO: implement the NPP lock function
    // ...
    // HINT: you can use uxTaskPriorityGet() and vTaskPrioritySet() to get and set the priority of a task
    return pdFAIL;
}

// non-preemptive protocol: unlock function
BaseType_t NPPunlock() {
    // TODO: implement the NPP unlock function
    // ...
    // HINT1: you can use uxTaskPriorityGet() and vTaskPrioritySet() to get and set the priority of a task
    // HINT2: make sure that only the task that owns the lock can release it
    return pdFAIL;
}