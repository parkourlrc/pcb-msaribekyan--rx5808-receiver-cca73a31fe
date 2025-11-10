#ifndef CHANNELS_H
#define CHANNELS_H

#include <stdint.h>

#define CHANNELS 8

typedef enum {
	BOSCAM_A,
	BOSCAM_B,
	BOSCAM_E,
	FATSHARK,
	RACEBAND,
	LOWRACE,

	BANDS
} RF_BAND;

char band_letter(RF_BAND band);
uint16_t channel_frequency(RF_BAND band, uint8_t channel);
uint32_t reg_b_frequency(uint16_t frequency, uint16_t divider);
uint32_t reg_b_band_channel(RF_BAND band, uint8_t channel, uint16_t divider);
#endif // CHANNELS_H
