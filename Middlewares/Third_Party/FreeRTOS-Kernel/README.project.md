# FreeRTOS kernel

This directory contains the source files required by this firmware from the
official FreeRTOS-Kernel V11.3.3 release. The upstream MIT license is retained
in `LICENSE.md`.

The selected port is `portable/GCC/ARM_CM7/r0p1`, appropriate for the
STM32F769 Cortex-M7 r0p1 core with the GCC hard-float ABI. Heap scheme 4 is
included for future dynamically created RTOS objects; the initial application,
idle, and timer tasks use static allocation.
