#include "utils/policies/npp/npp.h"

// Definition of a global semaphore used by the NPP protocol
struct NPPSemaphore
{
    TaskHandle_t owner; // current owner of the semaphore
    UBaseType_t originalPriority; // original priority of the owner task
    SemaphoreHandle_t mutex; // mutex to protect access to the semaphore
};
struct NPPSemaphore nppSem;
static UBaseType_t originalPriority;

// Function to initialize the NPP semaphore
void initNPP() {
    nppSem.owner = NULL;
    nppSem.originalPriority = 0;
    nppSem.mutex = xSemaphoreCreateMutex();
}

// non-preemptive protocol: lock function
BaseType_t NPPlock() {
    // save the current task's priority to update it in the unlock
    TaskHandle_t currentTask = xTaskGetCurrentTaskHandle();
    UBaseType_t currentPriority = uxTaskPriorityGet(currentTask);

    // give the current task the highest priority 
    vTaskPrioritySet(currentTask, configMAX_PRIORITIES - 1);

    //if (nppSem.owner != NULL) {
    if (xSemaphoreTake(nppSem.mutex, 0) != pdPASS){
        vTaskPrioritySet(currentTask, currentPriority);
        return pdFAIL;
    }

    nppSem.owner = currentTask;
    nppSem.originalPriority = currentPriority;

    return pdPASS;
}

// non-preemptive protocol: unlock function
BaseType_t NPPunlock() {
    TaskHandle_t currentTask = xTaskGetCurrentTaskHandle();

    // Check that the current task owns the lock
    if (nppSem.owner != currentTask) {
        return pdFAIL;
    }

    // Save the original priority locally
    UBaseType_t initialPriority = nppSem.originalPriority;

    // Release ownership
    nppSem.owner = NULL;

    // Release the mutex
    if (xSemaphoreGive(nppSem.mutex) != pdPASS) {
        nppSem.owner = currentTask;
        return pdFAIL;
    }

    // Restore the original priority
    vTaskPrioritySet(currentTask, initialPriority);

    return pdPASS;
}