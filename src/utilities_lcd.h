#ifndef UTILITIES_LCD_H_
#define UTILITIES_LCD_H_
#include "utilities.h"

void set_lcd_backlight(LCD_BACKLIGHT_TYPE level);
void configure_lcd_backlight(void);

void set_lcd_backlight(LCD_BACKLIGHT_TYPE level)
{
	// turn on/off backlight
	ioport_set_pin_level(LCD_BACKLIGHT_PIN, level);
}

void configure_lcd_backlight(void)
{
	// configure the backlight pin
	ioport_set_pin_dir(LCD_BACKLIGHT_PIN, IOPORT_DIR_OUTPUT);
}

#endif /* UTILITIES_LCD_H_ */