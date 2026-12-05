#ifndef UTILITIES_TC_H_
#define UTILITIES_TC_H_

volatile LED_STATE_TYPE bb_led_status; 

static void configure_tc(void)
{
	// mux value for TIMER_CLOCK5
	uint32_t ul_tcclks = 4;
	
	// get clock speed
	uint32_t ul_sysclk = sysclk_get_pba_hz();
	
	//TCO Config
	sysclk_enable_peripheral_clock(TC0);
	
	// initialize tc_a_val_f with number of ticks to generate a 2kHz square wave
	float tc_a_val_f = (ul_sysclk / 128) / 10;
	uint32_t tc_a_val = (uint32_t) tc_a_val_f; //values to write
	
	tc_init(TC0, 0, ul_tcclks | TC_CMR_CPCTRG); //3 timer channels option 1
	tc_write_rc(TC0, 0, tc_a_val); //writing value into counter a
	
	//enable interrupt
	NVIC_EnableIRQ((IRQn_Type) TC00_IRQn);
	tc_enable_interrupt(TC0, 0, TC_IER_CPCS);
	
	//start counters 0,1,2
	tc_start(TC0, 0);
}


// interrupt handler for the Timer Counter interrupt we configured
void TC00_Handler(void)
{
	// tc_get_status must be called to acknowledge that the 
	// interrupt was handled
	tc_get_status(TC0, 0);

	// if state is RUNNING
	if (system_state == RUNNING)
	{
		// we should be decrementing
		time_left_ms -= 100;
	}
	
}
#endif /* UTILITIES_TC_H_ */