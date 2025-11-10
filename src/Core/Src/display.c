#include "display.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"

#include <stdio.h>

void Display_Init(){
	ssd1306_Init();
}

void Display_SetupScreen(){
	ssd1306_Fill(Black);

	ssd1306_SetCursor(2,0);
	ssd1306_WriteString("Cobalt", Font_11x18, White);
	ssd1306_SetCursor(2,18);
	ssd1306_WriteString("VRX 5.8", Font_11x18, White);

	ssd1306_UpdateScreen();
}

void Display_PrintChannel(RF_BAND band, uint8_t channel, int8_t dbm){
	
	if(band >= BANDS || band < 0){
		return; // Invalid band
	}

	if(channel > CHANNELS || channel < 1){
		return;	// Invalid channel
	}

	ssd1306_Fill(Black);
	
	ssd1306_SetCursor(2,0);
	ssd1306_WriteChar(band_letter(band), Font_11x18, White);
	
	ssd1306_SetCursor(2,18);
	ssd1306_WriteChar(channel + '0', Font_11x18, White);

	uint16_t frequency = channel_frequency(band, channel);

	char str1[5];
	sprintf(str1, "%4d", frequency);
	ssd1306_SetCursor(2,36);
	ssd1306_WriteString(str1, Font_11x18, White);

	char str2[10];
	sprintf(str2, "dbm: %d", dbm);
	ssd1306_SetCursor(40,0);
	ssd1306_WriteString(str2, Font_11x18, White);

	ssd1306_UpdateScreen();
}
