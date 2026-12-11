#include "joystick.h"

extern ADC_HandleTypeDef hadc1;

static Joystick_t joystick;

static uint16_t ADC_Read(uint32_t channel)
{
	ADC_ChannelConfTypeDef sConfig = {0};

	sConfig.Channel = channel;
	sConfig.Rank = ADC_REGULAR_RANK_1;
	sConfig.SingleDiff = ADC_SINGLE_ENDED;
	sConfig.SamplingTime = ADC_SAMPLETIME_19CYCLES_5;
	sConfig.OffsetNumber = ADC_OFFSET_NONE;
	sConfig.Offset = 0;

	HAL_ADC_ConfigChannel(&hadc1, &sConfig);

	HAL_ADC_Start(&hadc1);

	HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);

	uint16_t value = HAL_ADC_GetValue(&hadc1);

	HAL_ADC_Stop(&hadc1);

	return value;
}

void Joystick_Update(void)
{
	joystick.x = ADC_Read(ADC_CHANNEL_2);
	joystick.y = ADC_Read(ADC_CHANNEL_1);

	joystick.button = !HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_10);
}

Joystick_t* Joystick_GetState(void)
{
	return &joystick;
}
