#ifndef COMMON_H_
#define COMMON_H_

// backlight LCD pins
#define LCD_BACKLIGHT_PIN PIN_PC05

// light sensor pin
#define LIGHT_SENSOR_PIN PIN_PA07

// breadboard LED macros
#define BREADBOARD_LED_PIN EXT1_PIN_6
#define BREADBOARD_LED_OFF 0
#define BREADBOARD_LED_ON 1

// breadboard button macros
#define BREADBOARD_BUTTON_PIN EXT1_PIN_7
#define BREADBOARD_BUTTON_PRESSED 1
#define BREADBOARD_BUTTON_UNPRESSED 0
#define SW1_PIN BREADBOARD_BUTTON_PIN
#define SW2_PIN EXT1_PIN_8

// define the number of pins on the microcontroller
#define NUM_MICROCONTROLLER_PINS 100

// configures the TWIM module needed for the temp sensor
#define CONF_BOARD_TWIMS3

// pin level enumeration
// "level" indicates the voltage level of
// the input, either high or low
typedef enum{
	PIN_LEVEL_LOW = 0,
	PIN_LEVEL_HIGH = 1
}PIN_LEVEL_TYPE;

// gpio input state enumeration
// "state" indicates the state of the button
// when taking the previous state into account
typedef enum{
	GPIO_INPUT_STATE_LOW = 0,
	GPIO_INPUT_STATE_RISING_EDGE = 1,
	GPIO_INPUT_STATE_HIGH = 2,
	GPIO_INPUT_STATE_FALLING_EDGE = 3
}GPIO_INPUT_STATE_TYPE;

// led state enumeration
typedef enum{
	LED_STATE_OFF = 0,
	LED_STATE_ON = 1
}LED_STATE_TYPE;

// LCD backlight status type
typedef enum{
	LCD_BACKLIGHT_OFF = 0,
	LCD_BACKLIGHT_ON = 1	
} LCD_BACKLIGHT_TYPE;

typedef enum{
	IDLE = 0,
	SELECT = 1,
	STARTING = 2,
	PAUSED = 3,
	RUNNING = 4,
	DONE = 5,
}DISHWASHER_STATE_MACHINE_TYPE;

volatile static DISHWASHER_STATE_MACHINE_TYPE system_state;
volatile static uint32_t time_left_ms;
volatile static LED_STATE_TYPE light;
volatile static bool sw0_pressed = false;

#endif /* COMMON_H_ */