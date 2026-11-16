# STM32F769I-disc0-standard-peripheral-template
STM32F769I-DISCO template using direct CMSIS/peripheral-register initialization
and FreeRTOS-Kernel V11.3.3. No STM32 HAL or LL drivers are used.

Board initialization runs before the scheduler. FreeRTOS then owns SysTick,
SVC, and PendSV and starts a statically allocated application task. The task
services deferred interrupt flags every millisecond and runs the existing
display/status work once per second.

Build with:

```sh
make -j4
```
