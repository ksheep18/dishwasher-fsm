#ifndef UTILITIES_LIGHT_SENSOR_H_
#define UTILITIES_LIGHT_SENSOR_H_
#include "common.h"
#include "utilities.h"
#include "utilities_lcd.h"

void configure_light_sensor(void);
void light_sensor_handler(void);
void turn_on_wireless_icon(void);
void turn_off_wireless_icon(void);

#define LIGHT_DETECTED false
#define DARK_DETECTED true

void configure_light_sensor(void)
{
	// set light sensor pin as an input
	ioport_set_pin_dir(LIGHT_SENSOR_PIN, IOPORT_DIR_INPUT);
	
	// set interrupt handler function to light_sensor_handler
	gpio_set_pin_callback(LIGHT_SENSOR_PIN, light_sensor_handler, 1);
	// enable interrupts from the light sensor pin
	gpio_enable_pin_interrupt(LIGHT_SENSOR_PIN);
}

void light_sensor_handler(void)
{
	// read the light sensor
	light = ioport_get_pin_level(LIGHT_SENSOR_PIN);
	
	// if light is detected
	if (light == LIGHT_DETECTED)
	{
		// turn on wireless icon
		turn_on_wireless_icon();
	}
	// if dark is detected
	else if (light == DARK_DETECTED) 
	{
		// turn off wireless icon
		turn_off_wireless_icon();
	}
}

void turn_on_wireless_icon()
{
	c42412a_show_icon(C42412A_ICON_WLESS_LEVEL_0);
	c42412a_show_icon(C42412A_ICON_WLESS_LEVEL_1);
	c42412a_show_icon(C42412A_ICON_WLESS_LEVEL_2);
	c42412a_show_icon(C42412A_ICON_WLESS_LEVEL_3);
}

void turn_off_wireless_icon()
{
	c42412a_clear_icon(C42412A_ICON_WLESS_LEVEL_0);
	c42412a_clear_icon(C42412A_ICON_WLESS_LEVEL_1);
	c42412a_clear_icon(C42412A_ICON_WLESS_LEVEL_2);
	c42412a_clear_icon(C42412A_ICON_WLESS_LEVEL_3);
}

#endif /* UTILITIES_LIGHT_SENSOR_H_ */
