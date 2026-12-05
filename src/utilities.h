#ifndef UTILITIES_H_
#define UTILITIES_H_
#include "common.h"
#include "conf_uart_serial.h"

volatile uint32_t ticks = 0;

// create function prototypes based on the function definitions below
GPIO_INPUT_STATE_TYPE check_gpio_input_state(int);

void SysTick_Handler(void);

static void configure_console(void);

/////////////////////////////////////////////////////////////////////////////
// Name: check_gpio_input_state
// Inputs: int pin_number - the pin number of the gpio input pin
// Outputs: GPIO_INPUT_STATE_TYPE gpio_input_state
// See definition of GPIO_INPUT_STATE_TYPE in common.h for possible values
// IMPORTANT TERMINOLOGY NOTE: the term "level" simply indicates the 0 or 1
// level of the input pin. The term "state" is more complex. It indicates
// the state of the input pin such as FALLING EDGE, LOW, RISING EDGE, or HIGH
// the state takes into account history, whereas level is just a 0 or 1
/////////////////////////////////////////////////////////////////////////////
GPIO_INPUT_STATE_TYPE check_gpio_input_state(int pin_number)
{
	// create static variables for current and previous pin input levels
	// Note on static variables: static variables retain their values even after
	// the function exits because they are stored in the static section of memory
	// rather than the stack. They are initialized to their initial values the
	// first time the function is called, but then they are not re-initialized
	// each time the function is called
	static PIN_LEVEL_TYPE current_pin_level[NUM_MICROCONTROLLER_PINS];
	static PIN_LEVEL_TYPE prev_pin_level[NUM_MICROCONTROLLER_PINS];
	// the following few lines of code are intended to be executed one time to
	// determine the initial state of the pin. This will prevent incorrectly
	// detecting an edge the first time the code is run
	static bool flags_initialized = false;
	static bool first_time_pin[NUM_MICROCONTROLLER_PINS];
	if(!flags_initialized)
	{
		for(int i=0; i < NUM_MICROCONTROLLER_PINS; i++)
		{
			first_time_pin[i] = true;
		}
		flags_initialized = true;
	}
	if(first_time_pin[pin_number])
	{
		current_pin_level[pin_number] = ioport_get_pin_level(pin_number);
		prev_pin_level[pin_number] = current_pin_level[pin_number];
		first_time_pin[pin_number] = false;
	}
	// create and initialize gpio_input_state
	// the initialization value is arbitrary because it will be
	// updated by the logic of the function
	GPIO_INPUT_STATE_TYPE gpio_input_state = GPIO_INPUT_STATE_LOW;
	
	// set previous pin level to current pin level to prepare to read the next pin level
	prev_pin_level[pin_number] = current_pin_level[pin_number];
	// read the GPIO input pin level
	current_pin_level[pin_number] = ioport_get_pin_level(pin_number);
	
	// if the current pin level is low
	if (current_pin_level[pin_number] == PIN_LEVEL_LOW)
	{
		// if the previous pin level is low
		if (prev_pin_level[pin_number] == PIN_LEVEL_LOW)
		{
			// GPIO input state is LOW
			gpio_input_state = GPIO_INPUT_STATE_LOW;
		}
		// if the previous pin level is high
		if (prev_pin_level[pin_number] == PIN_LEVEL_HIGH)
		{
			// GPIO input state is FALLING_EDGE
			gpio_input_state = GPIO_INPUT_STATE_FALLING_EDGE;
		}
	}
	// if the current pin level is high
	if (current_pin_level[pin_number] == PIN_LEVEL_HIGH)
	{
		// if the previous pin level is low
		if (prev_pin_level[pin_number] == PIN_LEVEL_LOW)
		{
			// GPIO input state is RISING_EDGE
			gpio_input_state = GPIO_INPUT_STATE_RISING_EDGE;
		}
		// if the previous pin level is high
		if (prev_pin_level[pin_number] == PIN_LEVEL_HIGH)
		{
			// GPIO input state is HIGH
			gpio_input_state = GPIO_INPUT_STATE_HIGH;
		}
	}
	
	return gpio_input_state;
}

void SysTick_Handler(void)
{
	ticks++;
}

static void mdelay(uint32_t delay_ms)
{
	// take a timestamp of when the delay function started
	uint32_t start_time = ticks;
	// find the timestamp of when the delay function should end
	uint32_t stop_time = start_time + delay_ms;
	
	// wait until number of ticks (curr time) reaches stop time
	// waiting until curr time >= stop time
	while( !(ticks >= stop_time) )
	{
		// do nothing
	}
}

static void configure_console(void)
{
	const usart_serial_options_t uart_serial_options = 
	{
		.baudrate = CONF_UART_BAUDRATE,
		.charlength = CONF_UART_CHAR_LENGTH,
		.paritytype = CONF_UART_PARITY,
		.stopbits = CONF_UART_STOP_BITS,
	};
	
	// Configure console
	stdio_serial_init(CONF_UART, &uart_serial_options);
}

#endif /* UTILITIES_H_ */