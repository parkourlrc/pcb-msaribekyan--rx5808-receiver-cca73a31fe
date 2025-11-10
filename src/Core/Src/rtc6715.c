#include "rtc6715.h"
#include "channels.h"

#define DELAY_SIZE 1

#define SYN_REG_A 0x00
#define SYN_REG_B 0x01

#define DIVIDER 0x08

#define DEFAULT_FREQUENCY 5865

void RTC6715_Select(RTC6715_HandleTypeDef *RTC6715_Handle){
	HAL_GPIO_WritePin(RTC6715_Handle->SPILE_PORT, RTC6715_Handle->SPILE_PIN, 0);
}

void RTC6715_Deselect(RTC6715_HandleTypeDef *RTC6715_Handle){
	HAL_GPIO_WritePin(RTC6715_Handle->SPILE_PORT, RTC6715_Handle->SPILE_PIN, 1);
}

void RTC6715_WriteBit(RTC6715_HandleTypeDef *RTC6715_Handle, uint8_t bit){
	HAL_GPIO_WritePin(RTC6715_Handle->SPICLK_PORT, RTC6715_Handle->SPICLK_PIN, 0);
	HAL_Delay(DELAY_SIZE);
	HAL_GPIO_WritePin(RTC6715_Handle->SPIDATA_PORT, RTC6715_Handle->SPIDATA_PIN, (bit & 1));
	HAL_Delay(DELAY_SIZE);
	HAL_GPIO_WritePin(RTC6715_Handle->SPICLK_PORT, RTC6715_Handle->SPICLK_PIN, 1);
	HAL_Delay(DELAY_SIZE);
	HAL_GPIO_WritePin(RTC6715_Handle->SPICLK_PORT, RTC6715_Handle->SPICLK_PIN, 0);
	HAL_Delay(DELAY_SIZE);
}

void RTC6715_ReadBit(RTC6715_HandleTypeDef *RTC6715_Handle, uint8_t* bit){
	// set clock high
	HAL_GPIO_WritePin(RTC6715_Handle->SPICLK_PORT, RTC6715_Handle->SPICLK_PIN, 0);
	HAL_Delay(DELAY_SIZE);
	HAL_GPIO_WritePin(RTC6715_Handle->SPICLK_PORT, RTC6715_Handle->SPICLK_PIN, 1);
	// set clock low
	HAL_Delay(DELAY_SIZE);
	*bit = HAL_GPIO_ReadPin(RTC6715_Handle->SPIDATA_PORT, RTC6715_Handle->SPIDATA_PIN);
}

void RTC6715_WriteRegister(RTC6715_HandleTypeDef *RTC6715_Handle, uint8_t reg, uint32_t value){
	RTC6715_Select(RTC6715_Handle);

	for(uint8_t i = 0; i < 4;i++){
		RTC6715_WriteBit(RTC6715_Handle, (reg>>i)&1);
	}

	RTC6715_WriteBit(RTC6715_Handle, 1); // R/W = 1 -> Write

	for(uint8_t i = 0;i < 20;i++){
		RTC6715_WriteBit(RTC6715_Handle, (value>>i)&1);
	}

	RTC6715_Deselect(RTC6715_Handle);
}

void RTC6715_ReadRegister(RTC6715_HandleTypeDef *RTC6715_Handle, uint8_t reg, uint32_t* value){
	RTC6715_Select(RTC6715_Handle);

	for(uint8_t i = 0; i < 4;i++){
		RTC6715_WriteBit(RTC6715_Handle, (reg>>i)&1);
	}
	
	RTC6715_WriteBit(RTC6715_Handle, 0); // R/W = 0 -> Read
	
	// set pin mode to write	
	GPIO_InitTypeDef data_init = {0};
	data_init.Pin = RTC6715_Handle->SPIDATA_PIN;
	data_init.Mode = GPIO_MODE_INPUT;
	data_init.Pull = GPIO_PULLDOWN;
	HAL_GPIO_Init(RTC6715_Handle->SPIDATA_PORT, &data_init);

	uint8_t recv_bit = 0;
	*value = 0;
	for(uint8_t i = 0;i < 20;i++){
		RTC6715_ReadBit(RTC6715_Handle, &recv_bit);
		*value |= (recv_bit & 1) << i; 
	}

	// set pin mode to read
	data_init.Mode = GPIO_MODE_OUTPUT_PP;
	data_init.Pull = GPIO_NOPULL;
	data_init.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(RTC6715_Handle->SPIDATA_PORT, &data_init);
	HAL_GPIO_WritePin(RTC6715_Handle->SPIDATA_PORT, RTC6715_Handle->SPIDATA_PIN, 0);
	RTC6715_Deselect(RTC6715_Handle);
}

void RTC6715_Init(RTC6715_HandleTypeDef *RTC6715_Handle){
	// Setup GPIO modes
	GPIO_InitTypeDef data_init = {0};
	data_init.Pin = RTC6715_Handle->SPIDATA_PIN;
	data_init.Mode = GPIO_MODE_OUTPUT_PP;
	data_init.Pull = GPIO_NOPULL;
	data_init.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(RTC6715_Handle->SPIDATA_PORT, &data_init);
	
	GPIO_InitTypeDef clock_init = {0};
	clock_init.Pin = RTC6715_Handle->SPICLK_PIN;
	clock_init.Mode = GPIO_MODE_OUTPUT_PP;
	clock_init.Pull = GPIO_NOPULL;
	clock_init.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(RTC6715_Handle->SPICLK_PORT, &clock_init);

	GPIO_InitTypeDef select_init = {0};
	select_init.Pin = RTC6715_Handle->SPILE_PIN;
	select_init.Mode = GPIO_MODE_OUTPUT_PP;
	select_init.Pull = GPIO_NOPULL;
	select_init.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(RTC6715_Handle->SPILE_PORT, &select_init);

	// GPIO reset values

	HAL_GPIO_WritePin(RTC6715_Handle->SPICLK_PORT, RTC6715_Handle->SPICLK_PIN, 0);
	HAL_GPIO_WritePin(RTC6715_Handle->SPIDATA_PORT, RTC6715_Handle->SPIDATA_PIN, 0);
	HAL_GPIO_WritePin(RTC6715_Handle->SPILE_PORT, RTC6715_Handle->SPILE_PIN, 1);
	
	// SET rtc6715 divider

	RTC6715_WriteRegister(RTC6715_Handle, SYN_REG_A, DIVIDER);
	
	// Defauilt channel
	
	RTC6715_SetFrequency(RTC6715_Handle, DEFAULT_FREQUENCY);
}

void RTC6715_SetFrequency(RTC6715_HandleTypeDef *RTC6715_Handle, uint16_t frequency){
	uint32_t reg_b = reg_b_frequency(frequency, DIVIDER);
	RTC6715_WriteRegister(RTC6715_Handle, SYN_REG_B, reg_b);
}

void RTC6715_SetChannel(RTC6715_HandleTypeDef *RTC6715_Handle, uint8_t band, uint8_t channel){
	uint32_t reg_b = reg_b_band_channel(band, channel, DIVIDER);
	RTC6715_WriteRegister(RTC6715_Handle, SYN_REG_B, reg_b);
}
