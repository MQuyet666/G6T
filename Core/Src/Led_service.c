#include "Led_service.h"

typedef enum
{
  LED_MODE_ALL_OFF = 0,
  LED_MODE_BLINK_YELLOW,
  LED_MODE_GREEN_ON,
  LED_MODE_RED_ON
} LedMode_t;

#define LED_CMD_NONE          0x00U
#define LED_CMD_BLINK_YELLOW  0x01U
#define LED_CMD_GREEN_ON      0x02U
#define LED_CMD_RED_ON        0x03U
#define YELLOW_BLINK_MS       300U
#define UART_TEST_BLINK_MS    100U
#define UART_TEST_TOGGLES     4U

static volatile LedMode_t ledMode = LED_MODE_ALL_OFF;
static volatile LedMode_t ledModeBeforeUartTest = LED_MODE_ALL_OFF;
static volatile uint8_t uartTestActive = 0U;
static volatile uint8_t uartTestToggleCount = 0U;

static void LED_SetAllOff(void)
{
  HAL_GPIO_WritePin(GPIOB, Xanh_Pin | Do_Pin | Vang_Pin, GPIO_PIN_RESET);
}

static void LED_ApplyMode(LedMode_t mode)
{
  ledMode = mode;

  if (mode == LED_MODE_BLINK_YELLOW)
  {
    LED_SetAllOff();
  }
  else if (mode == LED_MODE_GREEN_ON)
  {
    HAL_GPIO_WritePin(GPIOB, Xanh_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, Do_Pin | Vang_Pin, GPIO_PIN_RESET);
  }
  else if (mode == LED_MODE_RED_ON)
  {
    HAL_GPIO_WritePin(GPIOB, Do_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, Xanh_Pin | Vang_Pin, GPIO_PIN_RESET);
  }
  else
  {
    LED_SetAllOff();
  }
}

static void LED_StartUartConnectionTest(void)
{
  if (uartTestActive == 0U)
  {
    ledModeBeforeUartTest = ledMode;
  }

  uartTestActive = 1U;
  uartTestToggleCount = 0U;
  LED_SetAllOff();
}

static void LED_HandleUartTestInTimerIRQ(void)
{
  static uint32_t lastUartTestTick = 0U;

  if (uartTestActive == 0U)
  {
    return;
  }

  if ((HAL_GetTick() - lastUartTestTick) >= UART_TEST_BLINK_MS)
  {
    lastUartTestTick = HAL_GetTick();
    HAL_GPIO_TogglePin(GPIOB, Xanh_Pin | Do_Pin | Vang_Pin);
    uartTestToggleCount++;

    if (uartTestToggleCount >= UART_TEST_TOGGLES)
    {
      uartTestActive = 0U;
      uartTestToggleCount = 0U;
      LED_ApplyMode((LedMode_t)ledModeBeforeUartTest);
    }
  }
}

static void LED_HandleBlinkInTimerIRQ(void)
{
  static uint32_t lastBlinkTick = 0U;

  if (uartTestActive != 0U)
  {
    return;
  }

  if (ledMode != LED_MODE_BLINK_YELLOW)
  {
    return;
  }

  if ((HAL_GetTick() - lastBlinkTick) >= YELLOW_BLINK_MS)
  {
    lastBlinkTick = HAL_GetTick();
    HAL_GPIO_TogglePin(GPIOB, Vang_Pin);
  }
}

void LedService_Init(void)
{
  LED_SetAllOff();
  HAL_GPIO_WritePin(Button_deteter_GPIO_Port, Button_deteter_Pin, GPIO_PIN_SET);
}

void LedService_HandleUartByte(uint8_t rxByte)
{
  if (rxByte == LED_CMD_NONE)
  {
    LED_StartUartConnectionTest();
    return;
  }

  if (rxByte == LED_CMD_BLINK_YELLOW)
  {
    HAL_GPIO_WritePin(Button_deteter_GPIO_Port, Button_deteter_Pin, GPIO_PIN_RESET);
    LED_ApplyMode(LED_MODE_BLINK_YELLOW);
  }
  else if (rxByte == LED_CMD_GREEN_ON)
  {
    HAL_GPIO_WritePin(Button_deteter_GPIO_Port, Button_deteter_Pin, GPIO_PIN_SET);
    LED_ApplyMode(LED_MODE_GREEN_ON);
  }
  else if (rxByte == LED_CMD_RED_ON)
  {
    HAL_GPIO_WritePin(Button_deteter_GPIO_Port, Button_deteter_Pin, GPIO_PIN_SET);
    LED_ApplyMode(LED_MODE_RED_ON);
  }
}

void LedService_TimerIrqHandler(void)
{
  LED_HandleUartTestInTimerIRQ();
  LED_HandleBlinkInTimerIRQ();
}
