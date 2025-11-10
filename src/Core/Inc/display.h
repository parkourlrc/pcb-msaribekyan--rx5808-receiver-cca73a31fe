#ifndef DISPLAY_H
#define DISPLAY_H

#include "channels.h"

void Display_Init();
void Display_SetupScreen();
void Display_PrintChannel(RF_BAND band, uint8_t channel, int8_t dbm);

#endif // DISPLAY_H
