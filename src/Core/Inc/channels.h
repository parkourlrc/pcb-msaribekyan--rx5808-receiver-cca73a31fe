#ifndef CHANNELS_H
#define CHANNELS_H

#include <stdint.h>

typedef enum {
	BOSCAM_A = 0u,
	BOSCAM_B,
	BOSCAM_E,
	FATSHARK,
	RACEBAND,
	LOWRACE
} RF_BAND;

typedef enum {
	CHANNEL_1 = 0u,
	CHANNEL_2,
	CHANNEL_3,
	CHANNEL_4,
	CHANNEL_5,
	CHANNEL_6,
	CHANNEL_7,
	CHANNEL_8		
} RF_CHANNEL;

static const uint16_t channel_table[] = {
    5865, 5845, 5825, 5805, 5785, 5765, 5745, 5725, // A
    5733, 5752, 5771, 5790, 5809, 5828, 5847, 5866, // B
    5705, 5685, 5665, 5645, 5885, 5905, 5925, 5945, // E
    5740, 5760, 5780, 5800, 5820, 5840, 5860, 5880, // F
    5658, 5695, 5732, 5769, 5806, 5843, 5880, 5917, // R
    5333, 5373, 5413, 5453, 5493, 5533, 5574, 5613  // L
};

uint32_t reg_b_frequency(uint16_t frequency, uint16_t divider);
uint32_t reg_b_band_channel(RF_BAND band, RF_CHANNEL channel, uint16_t divider);
#endif // CHANNELS_H
