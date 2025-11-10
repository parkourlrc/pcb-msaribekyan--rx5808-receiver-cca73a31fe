#include "channels.h"

static const char channel_letter[] = {
	'A', // A
	'B', // B
	'E', // E
	'F', // F
	'R', // R
	'L', // L
};

static const uint16_t channel_table[BANDS][CHANNELS] = {
	{5865, 5845, 5825, 5805, 5785, 5765, 5745, 5725}, // A
	{5733, 5752, 5771, 5790, 5809, 5828, 5847, 5866}, // B
	{5705, 5685, 5665, 5645, 5885, 5905, 5925, 5945}, // E
	{5740, 5760, 5780, 5800, 5820, 5840, 5860, 5880}, // F
	{5658, 5695, 5732, 5769, 5806, 5843, 5880, 5917}, // R
	{5333, 5373, 5413, 5453, 5493, 5533, 5574, 5613}  // L
};

char band_letter(RF_BAND band){
	if(band >= BANDS || band < 0){
		return '0';
	}

	return channel_letter[band];
}

uint16_t channel_frequency(RF_BAND band, uint8_t channel){
	if(band >= BANDS || band < 0){
		band = 0; // Invalid band, use first band
	}

	if(channel > CHANNELS || channel < 1){
		channel = 1; // Invalid channel, use first channel
	}

	return channel_table[band][channel-1];
}

uint32_t reg_b_frequency(uint16_t frequency, uint16_t divider){
	uint32_t SYN_RF_N_REG;
	uint32_t SYN_RF_A_REG;

	uint16_t F_LO = divider*(frequency-479)/16;

	SYN_RF_N_REG = F_LO/32;
	SYN_RF_A_REG = (F_LO)%32;

	return (SYN_RF_N_REG << 7) | SYN_RF_A_REG;
}

uint32_t reg_b_band_channel(RF_BAND band, uint8_t channel, uint16_t divider){
	return reg_b_frequency(channel_frequency(band, channel), divider);
}
