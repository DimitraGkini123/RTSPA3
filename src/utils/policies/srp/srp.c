#include "utils/policies/srp/srp.h"
#include "utils/data_types/stack.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

// stack to keep track of the current system priority ceiling
static Stack globalCeilingStackInstance;
Stack * globalCeilingStack = &globalCeilingStackInstance;
// mutex to protect access to the stack
SemaphoreHandle_t stackMutex = NULL;
// TODO: declare any global variables you may need here
// ...
#define MAX_WAITING_TASKS 8
static TaskHandle_t waitingTasks[MAX_WAITING_TASKS];
static size_t waitingCount;

BaseType_t xSRPInit() 
{
    // TODO: Implement any necessary initialization of you global variables/data structures here
    // ...
    waitingCount = 0;

    // initialize the mutex used to protect the stack
    stackMutex = xSemaphoreCreateMutex();
    // initialize the global priority ceilings stack
    if(globalCeilingStack != NULL && xSemaphoreTake(stackMutex, portMAX_DELAY) == pdTRUE) {
        init(globalCeilingStack);
        xSemaphoreGive(stackMutex);
        return pdPASS;
    } else {
        printf("Error: Stack initialization failed\n");
        return pdFAIL;
    }
}

// Function to create and initialize an SRP semaphore
SRPSemaphoreHandle_t xCreateSemaphoreSRP()
{
    SRPSemaphoreHandle_t newSem = pvPortMalloc(sizeof(struct SRPSemaphore));
    newSem->owner = NULL;
    newSem->ceiling = 0;
    newSem->isLocked = pdFALSE;
    return newSem;
}

// Function to declare a task accesses a resource and update the resource's priority ceiling
void vSRPBindTaskToResource(SRPSemaphoreHandle_t srpSem, TaskHandle_t taskHandle) 
{
    // TODO: Implement this function
    // HINT1: This function should update the semaphore priority ceiling
    // HINT2: You can use uxTaskPriorityGet to get the priority of the task
    UBaseType_t priority = uxTaskPriorityGet(taskHandle);
    if(priority > srpSem->ceiling) {
        srpSem->ceiling = priority;
    }   
}

// Function to check if a task can start executing under SRP
BaseType_t xSRPExecutionStart()
{
    // TODO: Implement this function
    // HINT1: This function should check the current system ceiling
    // HINT2: You can use peek to get the top value of the stack
    // HINT3: Don't forget to protect against race conditions when accessing the stack
    // HINT4: Don't busy wait
    UBaseType_t priority = uxTaskPriorityGet(NULL);
    while(1){
        xSemaphoreTake(stackMutex, portMAX_DELAY);
        if (stackIsEmpty(globalCeilingStack) || peek(globalCeilingStack) < priority)
        {
            xSemaphoreGive(stackMutex);
            return pdPASS;
        }
        
        // Register the current task as waiting
        if (waitingCount >= MAX_WAITING_TASKS)
        {
            xSemaphoreGive(stackMutex);
            return pdFAIL;
        }

        waitingTasks[waitingCount++] =
            xTaskGetCurrentTaskHandle();

        xSemaphoreGive(stackMutex);

        // Block until notified
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    }
    return pdFAIL;
}

// Function to lock a resource using SRP
BaseType_t xSRPLock(SRPSemaphoreHandle_t srpSem) 
{
    // TODO: Implement this function
    // HINT1: This function should update the system ceiling
    // HINT2: You can use push to add a value to the stack
    // HINT3: Don't forget to protect against race conditions
    xSemaphoreTake(stackMutex, portMAX_DELAY);
    if (srpSem->isLocked == pdTRUE)
    {
        xSemaphoreGive(stackMutex);
        return pdFAIL;
    }
    UBaseType_t globalCeiling = 0;
    if (!stackIsEmpty(globalCeilingStack)) {
        globalCeiling = peek(globalCeilingStack);
    }
    UBaseType_t newCeiling = globalCeiling;
    if (srpSem->ceiling > globalCeiling) {
        newCeiling = srpSem->ceiling;
    }
    push(globalCeilingStack, newCeiling);

    srpSem->owner = xTaskGetCurrentTaskHandle();
    srpSem->isLocked = pdTRUE;

    xSemaphoreGive(stackMutex);

    return pdPASS;
}

// Function to unlock a resource using SRP
BaseType_t xSRPUnlock(SRPSemaphoreHandle_t srpSem) 
{
    // TODO: Implement this function
    // HINT1: This function should update the system ceiling
    // HINT2: You can use pop to remove the top value from the stack
    // HINT3: Don't forget to protect against race conditions
    xSemaphoreTake(stackMutex, portMAX_DELAY);

    if (srpSem->isLocked == pdFALSE ||
    srpSem->owner != xTaskGetCurrentTaskHandle())
    {
        xSemaphoreGive(stackMutex);
        return pdFAIL;
    }

    pop(globalCeilingStack);

    // Update resource state
    srpSem->owner = NULL;
    srpSem->isLocked = pdFALSE;

    // Notify all waiting tasks.
    // Keep stackMutex locked to prevent awakened
    // tasks from accessing the stack and waiting
    // list before the update is complete.
    for (size_t i = 0; i < waitingCount; i++)
    {
        xTaskNotifyGive(waitingTasks[i]);
    }

    // Clear the waiting list
    waitingCount = 0;

    xSemaphoreGive(stackMutex);

    return pdPASS;
}
