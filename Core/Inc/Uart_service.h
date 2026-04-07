#ifndef __UART_SERVICE_H
#define __UART_SERVICE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

void UartService_Init(UART_HandleTypeDef *huart);
void UartService_RxCpltCallback(UART_HandleTypeDef *huart);

#ifdef __cplusplus
}
#endif

#endif /* __UART_SERVICE_H */
