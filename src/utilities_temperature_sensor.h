/*
 * utilities_temperature_sensor.h
 *
 * Created: 9/24/2026 2:29:10 PM
 *  Author: Kiera_Shepperd1
 */ 


#ifndef UTILITIES_TEMPERATURE_SENSOR_H_
#define UTILITIES_TEMPERATURE_SENSOR_H_

typedef enum{
	CELSIUS = 0,
	FAHRENHEIT = 1
} TEMPERATURE_UNIT_TYPE;

volatile static TEMPERATURE_UNIT_TYPE u = CELSIUS;
uint8_t temp_sensor_addr = 0b1001111;

void initialize_temperature_sensor(void);
float read_temp_sensor(TEMPERATURE_UNIT_TYPE tempUnits);

void set_precision_10_bit(void);
void set_pr_to_temp_reg(void);
void receive_temp(uint8_t* data_buf_rx);

float get_temp_from_int(uint8_t* int_temp);
float celsuis_to_fahrenheit(float temp);

void initialize_temperature_sensor(void)
{
	// initialize twim_config struct
	struct twim_config twim_conf;
	twim_conf.twim_clk = sysclk_get_cpu_hz();
	twim_conf.speed = TWI_STD_MODE_SPEED;
	twim_conf.smbus = false;
	twim_conf.hsmode_speed = 0;
	twim_conf.data_setup_cycles = 0;
	twim_conf.hsmode_data_setup_cycles = 0;
	
	twim_conf.clock_drive_strength_low = 0;
	twim_conf.clock_slew_limit = 0;
	twim_conf.data_drive_strength_low = 0;
	twim_conf.data_slew_limit = 0;
	twim_conf.hs_clock_drive_strength_high = 0;
	twim_conf.hs_clock_drive_strength_low = 0;
	twim_conf.hs_clock_slew_limit = 0;
	twim_conf.hs_data_drive_strength_low = 0;
	twim_conf.hs_data_slew_limit = 0;
	
	// set configuration and callback
	twim_set_config(TWIM3, &twim_conf);
	twim_set_callback(TWIM3, 0, twim_default_callback, 1);
	
	// set precision on temp sensor to 12 bit
	set_precision_10_bit();
	
	// set pointer register to temperature register
	set_pr_to_temp_reg();
}

// returns temperature from temp sensor
float read_temp_sensor(TEMPERATURE_UNIT_TYPE tempUnits)
{
	// create data buffer
	uint8_t data_buf_rx[2];
	
	// receive temp
	receive_temp(data_buf_rx);
	
	// parse received data
	float temp = get_temp_from_int(&data_buf_rx);
	
	// convert to F if necessary
	if (tempUnits == FAHRENHEIT)
	{
		temp = celsuis_to_fahrenheit(temp);
	}
	
	return temp;
}

// sets precision on temp sensor to 12 bit
void set_precision_10_bit(void)
{
	// create and initialize data buffer
	uint8_t data_buf_tx[2];
	data_buf_tx[0] = 0b00000001;
	data_buf_tx[1] = 0b00100000;
	
	// initialize a twi package structure for transmitting
	twi_package_t packet_tx;
	packet_tx.chip = temp_sensor_addr;
	packet_tx.addr[0] = 0;
	packet_tx.addr[1] = 0;
	packet_tx.addr_length = 0;
	packet_tx.buffer = (void *) data_buf_tx;
	packet_tx.length = 2;
	
	packet_tx.addr[2] = 0;
	packet_tx.ten_bit = false;
	packet_tx.high_speed = false;
	packet_tx.high_speed_code = 0;
	
	// send packet
	twi_master_write(TWIM3, &packet_tx);
}

// sets the pointer register of the temperature sensor to the temp register
void set_pr_to_temp_reg(void)
{
	// create and initialize data buffer
	uint8_t data_buf_tx = 0b00000000;
	
	// initialize a twi package structure for transmitting
	twi_package_t packet_tx;
	packet_tx.chip = temp_sensor_addr;
	packet_tx.addr[0] = 0;
	packet_tx.addr[1] = 0;
	packet_tx.addr_length = 0;
	packet_tx.buffer = (void *) &data_buf_tx;
	packet_tx.length = 1;
	
	packet_tx.addr[2] = 0;
	packet_tx.ten_bit = false;
	packet_tx.high_speed = false;
	packet_tx.high_speed_code = 0;
	
	// send packet to initialize the temperature sensor precision (12 bit)
	twi_master_write(TWIM3, &packet_tx);
}

// requests temperature from the tensor sensor
void receive_temp(uint8_t* data_buf_rx)
{
	// initialize a twi package structure for receiving
	twi_package_t packet_rx;
	packet_rx.chip = temp_sensor_addr;
	packet_rx.addr[0] = 0;
	packet_rx.addr[1] = 0;
	packet_rx.addr_length = 0;
	packet_rx.buffer = (void *) data_buf_rx;
	packet_rx.length = 2;
		
	packet_rx.addr[2] = 0;
	packet_rx.ten_bit = false;
	packet_rx.high_speed = false;
	packet_rx.high_speed_code = 0;
		
	// read from temp sensor (request temp from temp register)
	twi_master_read(TWIM3, &packet_rx);
}

// converts from int format of temp sensor to a floating point number
float get_temp_from_int(uint8_t* int_temp)
{
	// bit 15 is sign (only pos=always 0, so can ignore)
	// bit 14-8 are int part, bit 7-4 are floating pt part
	// bits 3-0 = 0, so can ignore
	
	// get the integer portion of the data, first byte
	uint8_t int_part = int_temp[0];
	
	// get the floating portion of the data, second byte
	uint8_t second_byte = int_temp[1];
	// parse the data, divide by 2^8=256
	float floating_part = second_byte / 256.0;
	
	// add integer and floating portions together
	float temp = int_part + floating_part;
	
	return temp;
}

// converts temp in Celsius to Fahrenheit
float celsuis_to_fahrenheit(float temp)
{
	temp = temp * 1.8 + 32;	
	return temp;
}

#endif /* UTILITIES_TEMPERATURE_SENSOR_H_ */