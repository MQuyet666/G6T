#include "fame.h"
#include "main.h"

extern UART_HandleTypeDef huart2;

#define FAME_HEAD_0                0x1FU
#define FAME_HEAD_1                0x2FU
#define FAME_HEAD_2                0x3FU
#define FAME_HEAD_3                0xFFU
#define FAME_DIR_PC_TO_MCU         0x00U
#define FAME_DIR_MCU_TO_PC         0x01U
#define FAME_STATUS_SUCCESS        0x06U
#define FAME_STATUS_FAILED         0x15U

#define FAME_CMD_RGB_BLINK_TEST    0x00U
#define FAME_CMD_POWER             0x01U
#define FAME_CMD_BUTTON_BUZZER     0x02U
#define FAME_CMD_SET_CALIB         0x03U
#define FAME_CMD_SET_WDI           0x04U

#define FAME_DATA_OFF              0x00U
#define FAME_DATA_ON               0x01U

#define FAME_FRAME_LEN             8U
#define FAME_RGB_BLINK_MS          100U
#define FAME_RGB_BLINK_TOGGLES     6U
#define FAME_BUTTON_BUZZER_TICKS   6000U

static uint8_t s_rxFrame[FAME_FRAME_LEN];
static uint8_t s_rxIndex = 0U;
static uint8_t s_buttonBuzzerTestEnabled = 0U;
static uint8_t s_rgbBlinkTestActive = 0U;
static uint8_t s_rgbBlinkToggleCount = 0U;
static uint16_t s_buttonBuzzerTicksRemaining = 0U;
static uint8_t s_buttonBuzzerResponsePending = 0U;

static uint8_t Fame_CalcBcc(const uint8_t *buf, uint8_t len)
{
  uint8_t bcc = 0U;
  uint8_t i;

  for (i = 0U; i < len; i++)
  {
    bcc ^= buf[i];
  }

  return bcc;
}

static void Fame_SendResponse(UART_HandleTypeDef *huart, uint8_t cmd, uint8_t status)
{
  uint8_t txFrame[FAME_FRAME_LEN];

  txFrame[0] = FAME_HEAD_0;
  txFrame[1] = FAME_HEAD_1;
  txFrame[2] = FAME_HEAD_2;
  txFrame[3] = FAME_HEAD_3;
  txFrame[4] = FAME_DIR_MCU_TO_PC;
  txFrame[5] = cmd;
  txFrame[6] = status;
  txFrame[7] = Fame_CalcBcc(txFrame, FAME_FRAME_LEN - 1U);

  (void)HAL_UART_Transmit(huart, txFrame, FAME_FRAME_LEN, 100U);
}

static uint8_t Fame_HandleCommand(uint8_t cmd, uint8_t data)
{
  if (cmd == FAME_CMD_RGB_BLINK_TEST)
  {
	  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);
    if (data == FAME_DATA_OFF)
    {
    	 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);
      HAL_GPIO_WritePin(Power_detecter_GPIO_Port, Power_detecter_Pin, GPIO_PIN_RESET);
      s_rgbBlinkTestActive = 1U;
      s_rgbBlinkToggleCount = 0U;
      HAL_GPIO_WritePin(GPIOB, Xanh_Pin | Do_Pin | Vang_Pin, GPIO_PIN_RESET);
      
      return FAME_STATUS_SUCCESS;
    }

    return FAME_STATUS_FAILED;
  }

  if (cmd == FAME_CMD_POWER)
  {
    if (data == FAME_DATA_OFF)
    {
      HAL_GPIO_WritePin(Power_detecter_GPIO_Port, Power_detecter_Pin, GPIO_PIN_SET);
      return FAME_STATUS_SUCCESS;
    }

    if (data == FAME_DATA_ON)
    {
      HAL_GPIO_WritePin(Power_detecter_GPIO_Port, Power_detecter_Pin, GPIO_PIN_SET);
      return FAME_STATUS_SUCCESS;
    }
    HAL_GPIO_WritePin(Power_detecter_GPIO_Port, Power_detecter_Pin, GPIO_PIN_RESET);
    return FAME_STATUS_FAILED;
  }

  if (cmd == FAME_CMD_BUTTON_BUZZER)
  {

    if (data != FAME_DATA_OFF)
    {
      return FAME_STATUS_FAILED;
    }

    /* Stop RGB blink test so it does not override button-buzzer LED state. */
    s_rgbBlinkTestActive = 0U;
    s_rgbBlinkToggleCount = 0U;

    HAL_GPIO_WritePin(GPIOB, Xanh_Pin | Do_Pin | Vang_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(Button_deteter_GPIO_Port, Button_deteter_Pin, GPIO_PIN_RESET); // Set button detector pin
    HAL_GPIO_WritePin(Power_detecter_GPIO_Port, Power_detecter_Pin, GPIO_PIN_SET);
    s_buttonBuzzerTestEnabled = 1U;
    s_buttonBuzzerTicksRemaining = FAME_BUTTON_BUZZER_TICKS;
    s_buttonBuzzerResponsePending = 1U;
    if(HAL_GPIO_ReadPin(Power_detecter_GPIO_Port,Senser_Pin)==RESET)
    	return FAME_STATUS_SUCCESS;
    else{
    	FAME_STATUS_FAILED;
    }
  }

  if (cmd == FAME_CMD_SET_CALIB)
  {
    if (data == FAME_DATA_ON)
    {
      HAL_GPIO_WritePin(GPIOA, Set_Calib_Pin, GPIO_PIN_RESET);
    	 HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);

      return FAME_STATUS_SUCCESS;
    }

    if (data == FAME_DATA_OFF)
    {
      HAL_GPIO_WritePin(Set_Calib_GPIO_Port, Set_Calib_Pin, GPIO_PIN_RESET);
      return FAME_STATUS_SUCCESS;
    }

    return FAME_STATUS_FAILED;
  }

  if (cmd == FAME_CMD_SET_WDI)
  {
    if (data == FAME_DATA_ON)
    {
      HAL_GPIO_WritePin(WDI_GPIO_Port, WDI_Pin, GPIO_PIN_SET);
      return FAME_STATUS_SUCCESS;
    }

    if (data == FAME_DATA_OFF)
    {
      HAL_GPIO_WritePin(WDI_GPIO_Port, WDI_Pin, GPIO_PIN_RESET);
      return FAME_STATUS_SUCCESS;
    }

    return FAME_STATUS_FAILED;
  }

  return FAME_STATUS_FAILED;
}

void Fame_Init(void)
{
  s_rxIndex = 0U;
  s_buttonBuzzerTestEnabled = 0U;
  s_rgbBlinkTestActive = 0U;
  s_rgbBlinkToggleCount = 0U;
  s_buttonBuzzerTicksRemaining = 0U;
  s_buttonBuzzerResponsePending = 0U;
}

void Fame_ProcessReceivedByte(uint8_t byte, UART_HandleTypeDef *huart)
{
  uint8_t cmd;
  uint8_t data;
  uint8_t status;
  uint8_t responsePendingBefore;

  if (s_rxIndex == 0U)
  {
    if (byte != FAME_HEAD_0)
    {
      return;
    }
  }
  else if (s_rxIndex == 1U)
  {
    if (byte != FAME_HEAD_1)
    {
      s_rxIndex = (byte == FAME_HEAD_0) ? 1U : 0U;
      return;
    }
  }
  else if (s_rxIndex == 2U)
  {
    if (byte != FAME_HEAD_2)
    {
      s_rxIndex = (byte == FAME_HEAD_0) ? 1U : 0U;
      return;
    }
  }
  else if (s_rxIndex == 3U)
  {
    if (byte != FAME_HEAD_3)
    {
      s_rxIndex = (byte == FAME_HEAD_0) ? 1U : 0U;
      return;
    }
  }

  s_rxFrame[s_rxIndex] = byte;
  s_rxIndex++;

  if (s_rxIndex < FAME_FRAME_LEN)
  {
    return;
  }

  s_rxIndex = 0U;

  if (s_rxFrame[4] != FAME_DIR_PC_TO_MCU)
  {
    return;
  }

  if (s_rxFrame[7] != Fame_CalcBcc(s_rxFrame, FAME_FRAME_LEN - 1U))
  {
    Fame_SendResponse(huart, s_rxFrame[5], FAME_STATUS_FAILED);
    return;
  }

  cmd = s_rxFrame[5];
  data = s_rxFrame[6];
  responsePendingBefore = s_buttonBuzzerResponsePending;
  status = Fame_HandleCommand(cmd, data);

  if ((cmd == FAME_CMD_BUTTON_BUZZER) && (s_buttonBuzzerResponsePending != responsePendingBefore))
  {
    return;
  }

  Fame_SendResponse(huart, cmd, status);
}

void Fame_TimerIrqHandler(void)
{
  static uint32_t lastRgbBlinkTick = 0U;

  if (s_rgbBlinkTestActive != 0U)
  {
    if ((HAL_GetTick() - lastRgbBlinkTick) >= FAME_RGB_BLINK_MS)
    {
      lastRgbBlinkTick = HAL_GetTick();
      HAL_GPIO_TogglePin(GPIOB, Xanh_Pin | Do_Pin | Vang_Pin);
      s_rgbBlinkToggleCount++;

      if (s_rgbBlinkToggleCount >= FAME_RGB_BLINK_TOGGLES)
      {
        s_rgbBlinkTestActive = 0U;
        s_rgbBlinkToggleCount = 0U;
        HAL_GPIO_WritePin(GPIOB, Xanh_Pin | Do_Pin | Vang_Pin, GPIO_PIN_RESET);
      }
    }
  }

  if (s_buttonBuzzerTestEnabled == 0U)
  {
    return;
  }

  if (s_buttonBuzzerTicksRemaining > 0U)
  {
    s_buttonBuzzerTicksRemaining--;
  }

  if (s_buttonBuzzerTicksRemaining == 0U)
  {
    HAL_GPIO_WritePin(GPIOB, Xanh_Pin | Do_Pin | Vang_Pin, GPIO_PIN_RESET);
    s_buttonBuzzerTestEnabled = 0U;

    if (s_buttonBuzzerResponsePending != 0U)
    {
      Fame_SendResponse(&huart2, FAME_CMD_BUTTON_BUZZER, FAME_STATUS_SUCCESS);
      s_buttonBuzzerResponsePending = 0U;
    }
  }

}
