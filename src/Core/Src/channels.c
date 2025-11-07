#include "channels.h"

uint32_t reg_b_frequency(uint16_t frequency, uint16_t divider){
	uint32_t SYN_RF_N_REG;
	uint32_t SYN_RF_A_REG;

	uint16_t F_LO = divider*(frequency-479)/16;

	SYN_RF_N_REG = F_LO/32;
	SYN_RF_A_REG = (F_LO)%32;

	return (SYN_RF_N_REG << 7) | SYN_RF_A_REG;
}

uint32_t reg_b_band_channel(RF_BAND band, RF_CHANNEL channel, uint16_t divider){
	return reg_b_frequency(channel_table[8 * band + channel], divider);
}
