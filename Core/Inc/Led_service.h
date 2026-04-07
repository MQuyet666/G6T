#ifndef __LED_SERVICE_H
#define __LED_SERVICE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

void LedService_Init(void);
void LedService_HandleUartByte(uint8_t rxByte);
void LedService_TimerIrqHandler(void);

#ifdef __cplusplus
}
#endif

#endif /* __LED_SERVICE_H */
