#include "Uart_service.h"

#include "fame.h"

static UART_HandleTypeDef *s_uart = NULL;
static uint8_t s_rxByte = 0U;

void UartService_Init(UART_HandleTypeDef *huart)
{
  s_uart = huart;
  Fame_Init();
  (void)HAL_UART_Receive_IT(s_uart, &s_rxByte, 1);
}

void UartService_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if ((s_uart == NULL) || (huart->Instance != s_uart->Instance))
  {
    return;
  }

  Fame_ProcessReceivedByte(s_rxByte, s_uart);
  (void)HAL_UART_Receive_IT(s_uart, &s_rxByte, 1);
}
