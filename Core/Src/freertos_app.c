#include "freertos_app.h"

#include "FreeRTOS.h"
#include "main.h"
#include "task.h"

#define APP_TASK_STACK_WORDS  1024U
#define APP_TASK_PRIORITY     (tskIDLE_PRIORITY + 2U)

static StaticTask_t appTaskControlBlock;
static StackType_t appTaskStack[APP_TASK_STACK_WORDS];

static void ApplicationTask(void *argument)
{
  (void)argument;
  TickType_t lastWake = xTaskGetTickCount();
  uint32_t previousSecond = UINT32_MAX;

  printf("FreeRTOS scheduler started at %lu Hz\n",
         (unsigned long)configTICK_RATE_HZ);

  for (;;)
  {
    Flags_Handler();

    const uint32_t uptimeMs = (uint32_t)xTaskGetTickCount();
    sysQuantum = uptimeMs;
    millis = uptimeMs;
    seconds = uptimeMs / 1000U;
    minutes = seconds / 60U;
    if (seconds != previousSecond)
    {
      previousSecond = seconds;
      FLAG_SET(_GLOBALREG_, _SECF_);
    }

    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(1U));
  }
}

void FreeRTOS_AppStart(void)
{
  TaskHandle_t task = xTaskCreateStatic(ApplicationTask, "app",
                                        APP_TASK_STACK_WORDS, NULL,
                                        APP_TASK_PRIORITY, appTaskStack,
                                        &appTaskControlBlock);
  if (task == NULL)
  {
    Error_Handler();
  }

  vTaskStartScheduler();
  Error_Handler();
}

void FreeRTOS_AssertFailed(const char *file, int line)
{
  taskDISABLE_INTERRUPTS();
  printf("FreeRTOS assert: %s:%d\n", file, line);
  for (;;)
  {
    if ((CoreDebug->DHCSR & CoreDebug_DHCSR_C_DEBUGEN_Msk) != 0U)
    {
      __BKPT(0);
    }
    __WFI();
  }
}

void vApplicationMallocFailedHook(void)
{
  FreeRTOS_AssertFailed("malloc", 0);
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *taskName)
{
  (void)task;
  (void)taskName;
  FreeRTOS_AssertFailed("stack overflow", 0);
}

void vApplicationGetIdleTaskMemory(StaticTask_t **taskControlBlock,
                                   StackType_t **stackBuffer,
                                   configSTACK_DEPTH_TYPE *stackSize)
{
  static StaticTask_t idleTaskControlBlock;
  static StackType_t idleTaskStack[configMINIMAL_STACK_SIZE];
  *taskControlBlock = &idleTaskControlBlock;
  *stackBuffer = idleTaskStack;
  *stackSize = configMINIMAL_STACK_SIZE;
}

void vApplicationGetTimerTaskMemory(StaticTask_t **taskControlBlock,
                                    StackType_t **stackBuffer,
                                    configSTACK_DEPTH_TYPE *stackSize)
{
  static StaticTask_t timerTaskControlBlock;
  static StackType_t timerTaskStack[configTIMER_TASK_STACK_DEPTH];
  *taskControlBlock = &timerTaskControlBlock;
  *stackBuffer = timerTaskStack;
  *stackSize = configTIMER_TASK_STACK_DEPTH;
}
