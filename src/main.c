/**
 * \file
 *
 * \brief Empty user application template
 *
 */

/**
 * \mainpage User Application template doxygen documentation
 *
 * \par Empty user application template
 *
 * This is a bare minimum user application template.
 *
 * For documentation of the board, go \ref group_common_boards "here" for a link
 * to the board-specific documentation.
 *
 * \par Content
 *
 * -# Include the ASF header files (through asf.h)
 * -# Minimal main function that starts with a call to board_init()
 * -# Basic usage of on-board LED and button
 * -# "Insert application code here" comment
 *
 */

#include <asf.h>
#include "common.h"
#include "utilities.h"
#include "utilities_temperature_sensor.h"
#include "utilities_light_sensor.h"
#include "utilities_tc.h"
#include "utilities_lcd.h"

void display_stopwatch_time(uint32_t ms_value);
void display_temp(float temp, TEMPERATURE_UNIT_TYPE unit);

void display_stopwatch_time(uint32_t ms_value)
{
	// clear colon from screen
	c42412a_clear_icon(C42412A_ICON_COLON);
	
	// get display value in deci-seconds (seconds with 1 decimal places)
	uint32_t display_val =  ms_value / 100;
	
	// display the value numerically
	c42412a_show_numeric_dec(display_val);
	// put the decimal point after first 3 digits
	c42412a_show_icon(C42412A_ICON_DOT_4);

	return;
}

void display_temp(float temp, TEMPERATURE_UNIT_TYPE unit)
{
	// if the temp is a single digit before the fraction
	if (temp < 10)
	{
		// put the dot right after the first digit
		c42412a_show_icon(C42412A_ICON_DOT_2);
	}
	else
	{
		// else put the dot right after the second digit
		c42412a_show_icon(C42412A_ICON_DOT_3);
	}
	
	// multiply temp by 10000 to clear the decimal
	temp *= 10000;
	// convert to a string, board can't fit more than 5 char
	char string_temp[7];
	sprintf(string_temp, "%7f", temp);
	// null character at the end
	string_temp[6] = 0;
	
	// display temperature
	c42412a_show_text(string_temp);
	
	if (unit == CELSIUS)
	{
		// clear the F icon and display the C icon
		c42412a_clear_icon(C42412A_ICON_DEGREE_F);
		c42412a_show_icon(C42412A_ICON_DEGREE_C);
	}
	else if (unit == FAHRENHEIT)
	{
		// clear the C icon and display the F icon
		c42412a_clear_icon(C42412A_ICON_DEGREE_C);
		c42412a_show_icon(C42412A_ICON_DEGREE_F);
	}
}

#include "utilities_eic.h"

int main (void)
{
	// initialize the board
	board_init();
	
	// initialize the system clock
	sysclk_init();
	// configure the SysTick reset ticks to be equal to 1 ms
	SysTick_Config(sysclk_get_cpu_hz() / 1000);
	
	// initialize the LCD display
	c42412a_init();
	// configure LCD backlight
	configure_lcd_backlight();
	
	// setup EIC pins (for SW0 button press IRQ)
	eic_setup();	
	initialize_temperature_sensor();
	
	// configure light sensor and timer counter
	configure_tc();
	configure_light_sensor();
	
	// set priorities for IRQs
	// counter for delays
	NVIC_SetPriority(SysTick_IRQn, 1);
	// timer counter for running timer
	NVIC_SetPriority(TC00_IRQn, 2);
	// light sensor
	NVIC_SetPriority(GPIO_0_IRQn, 4);
	// TODO temp sensor
	NVIC_SetPriority(TWIM3_IRQn, 3);
	// SW0 button press
	NVIC_SetPriority(GPIO_PUSH_BUTTON_EIC_IRQ, 5);
	
	// initialize SW1 and SW2 pins
	ioport_set_pin_dir(SW1_PIN, IOPORT_DIR_INPUT);
	ioport_set_pin_mode(SW1_PIN, IOPORT_MODE_PULLDOWN);
	
	ioport_set_pin_dir(SW2_PIN, IOPORT_DIR_INPUT);
	ioport_set_pin_mode(SW2_PIN, IOPORT_MODE_PULLDOWN);
	
	// configure BREADBOARD_LED_PIN
	ioport_set_pin_dir(BREADBOARD_LED_PIN, IOPORT_DIR_OUTPUT);
	ioport_set_pin_level(BREADBOARD_LED_PIN, BREADBOARD_LED_OFF);
	
	// initialize system state
	system_state = IDLE;
	// make input variables and initialize
	GPIO_INPUT_STATE_TYPE sw1_button_state, sw2_button_state;

	// make system utilities variables
	uint8_t cycle_num;
	
	char cycle_txt[6] = "CYCLE\0";
	char wash_txt[6] = " WASH\0";
	char close_txt[6] = "CLOSE\0";
	char done_txt[6] = " DONE\0";
	
	// turn LCD backlight on (stays on entire operation)
	set_lcd_backlight(LCD_BACKLIGHT_ON);
		
	// set wireless icon correctly to start
	light = ioport_get_pin_level(LIGHT_SENSOR_PIN);
	
	if (light == LIGHT_DETECTED)
	{
		turn_on_wireless_icon();
	}
	else if (light == DARK_DETECTED)
	{
		turn_off_wireless_icon();
	}
	
	c42412a_clear_numeric_dec();
	c42412a_clear_icon(C42412A_ICON_DOT_4);
	
	while (1)
	{
		// scan for input from both buttons
		sw1_button_state = check_gpio_input_state(SW1_PIN);
		sw2_button_state = check_gpio_input_state(SW2_PIN);
		
		uint32_t timer_paused_dur;
		uint32_t pause_start;
		
		// switch statement over the states
		switch (system_state)
		{
			case (IDLE):
			
			// if SW1 pressed
			if (sw1_button_state == GPIO_INPUT_STATE_RISING_EDGE)
			{
				// change to SELECT state
				system_state = SELECT;
				cycle_num = 1;
				c42412a_clear_text();
			}
			
			
			//txt_data = strcpy(txt_data, "CLEAR\0");
			c42412a_show_text((uint8_t const*) cycle_txt);
			
			break;
			
			case (SELECT):
			// if SW1 is pressed
			if (sw1_button_state == GPIO_INPUT_STATE_RISING_EDGE)
			{
				// increment cycle
				if (cycle_num == 3)
				{
					cycle_num = 1;
				}
				else
				{
					cycle_num += 1;
				}
			}
			
			// if SW2 is pressed
			if (sw2_button_state == GPIO_INPUT_STATE_RISING_EDGE)
			{
				// set time left based on cycle number
				switch (cycle_num)
				{
					case (1):
					time_left_ms = 5000;
					break;
					
					case(2):
					time_left_ms = 10000;
					break;
					
					case(3):
					time_left_ms = 15000;
					break;
				}
				
				system_state = STARTING;
				c42412a_clear_numeric_dec();
			}
			
			// in RUNNING state, display current cycle_num
			c42412a_show_numeric_dec((int32_t) cycle_num);
			
			break;
			
			case (STARTING):
			// display starting sequence
			for(uint8_t i = 0; i < 3; i+=1)
			{
				//txt_data = strcpy(txt_data, "WASH\0");
				c42412a_show_text((uint8_t const*) wash_txt);
				mdelay(500);
				
				c42412a_clear_text();
				mdelay(500);
			}
			
			// if light sensor detects light
			if (light == LIGHT_DETECTED)
			{
				// change system state to PAUSED
				system_state = PAUSED;
			}
			
			// if light sensor does not detect light
			if (light == DARK_DETECTED)
			{
				// change system state to RUNNING
				system_state = RUNNING;
			}
			
			break;
			
			case (PAUSED):
			// if light sensor does not detect light
			if (light == DARK_DETECTED)
			{
				// change system state to RUNNING
				system_state = RUNNING;
				// clear text
				c42412a_clear_text();
			}
			
			// in PAUSED state: 
			
			// display "CLOSE" and turn off play icon
			c42412a_show_text((uint8_t const*) close_txt);
			c42412a_clear_icon(C42412A_ICON_AUDIO_PLAY);
			
			// turn breadboard LED off
			ioport_set_pin_level(BREADBOARD_LED_PIN, BREADBOARD_LED_OFF);
						
			break;
			
			case (RUNNING):
			if (light == LIGHT_DETECTED)
			{
				// change system state to PAUSED
				system_state = PAUSED;
				c42412a_clear_numeric_dec();
			}
			
			if (time_left_ms <= 0)
			{
				// change system state to DONE
				system_state = DONE;
			}
			
			// in RUNNING state:
			
			// display play icon
			c42412a_show_icon(C42412A_ICON_AUDIO_PLAY);
			
			// illuminate breadboard LED
			ioport_set_pin_level(BREADBOARD_LED_PIN, BREADBOARD_LED_ON);
			
			// display time_left_ms
			display_stopwatch_time(time_left_ms);
			c42412a_clear_icon(C42412A_ICON_DOT_3);
			c42412a_clear_icon(C42412A_ICON_DEGREE_F);
			
			break;
			
			case (DONE):
			// clear decimal pt and play icon from screen
			c42412a_clear_icon(C42412A_ICON_AUDIO_PLAY);
			c42412a_clear_icon(C42412A_ICON_DOT_4);
			
			// display DONE to LCD
			//txt_data = strcpy(txt_data, "DONE\0");
			c42412a_show_text((uint8_t const*) done_txt);
			
			// wait for 3 seconds
			mdelay(3000);
			
			// clear text
			c42412a_clear_text();
			// change state to IDLE
			system_state = IDLE;
			
			break;
		}
		
		// mechanical bounce filtering
		mdelay(10);
	}
}
