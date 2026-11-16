#ifndef FREERTOS_APP_H
#define FREERTOS_APP_H

/** Create application tasks and start the scheduler; does not return. */
void FreeRTOS_AppStart(void);

/** FreeRTOS assertion endpoint. */
void FreeRTOS_AssertFailed(const char *file, int line);

#endif /* FREERTOS_APP_H */
