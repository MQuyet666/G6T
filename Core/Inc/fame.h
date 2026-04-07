#ifndef __FAME_H
#define __FAME_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

void Fame_Init(void);
void Fame_ProcessReceivedByte(uint8_t byte, UART_HandleTypeDef *huart);
void Fame_TimerIrqHandler(void);

#ifdef __cplusplus
}
#endif

#endif /* __FAME_H */
