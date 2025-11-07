#ifndef RTC6715_H
#define RTC6715_H

#include "stm32f0xx_hal.h"

typedef struct RTC6715_HandleTypeDef {
	GPIO_TypeDef * SPIDATA_PORT;
	uint16_t SPIDATA_PIN;
	GPIO_TypeDef * SPICLK_PORT;
	uint16_t SPICLK_PIN;
	GPIO_TypeDef * SPILE_PORT;
	uint16_t SPILE_PIN;
} RTC6715_HandleTypeDef;

void RTC6715_Init(RTC6715_HandleTypeDef *RTC6715_Handle);
void RTC6715_ReadRegister(RTC6715_HandleTypeDef *RTC6715_Handle, uint8_t reg, uint32_t* value);
void RTC6715_SetFrequency(RTC6715_HandleTypeDef *RTC6715_Handle, uint16_t frequency);
void RTC6715_SetChannel(RTC6715_HandleTypeDef *RTC6715_Handle, uint8_t band, uint8_t channel);

#endif // RTC6715_H
