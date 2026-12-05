#ifndef UTILITIES_EIC_H_
#define UTILITIES_EIC_H_
/**
* \brief Interrupt handler for EIC interrupt.
*/

uint8_t i = 0;

static void eic_callback(void)
{
	/* Check if EIC push button line interrupt line is pending. */
	if (eic_line_interrupt_is_pending(EIC, GPIO_PUSH_BUTTON_EIC_LINE))
	{
		eic_line_clear_interrupt(EIC, GPIO_PUSH_BUTTON_EIC_LINE);
		
		// read temp
		float temp = read_temp_sensor(FAHRENHEIT);
		
		// display temp
		display_temp(temp, FAHRENHEIT);
		c42412a_clear_icon(C42412A_ICON_DOT_4);
		
		if (i == 4)
		{
			i = 0;
		}
		else
		{
			i += 1;
		}
	}
}
/**
* Configure push button 0 to generate an EIC interrupt.
*/
static void eic_setup(void)
{
	struct eic_line_config eic_line_conf;
	eic_line_conf.eic_mode = EIC_MODE_LEVEL_TRIGGERED;
	eic_line_conf.eic_edge = EIC_EDGE_RISING_EDGE;
	eic_line_conf.eic_level = EIC_LEVEL_LOW_LEVEL;
	eic_line_conf.eic_filter = EIC_FILTER_DISABLED;
	eic_line_conf.eic_async = EIC_ASYNCH_MODE;
	eic_enable(EIC);
	eic_line_set_config(EIC, GPIO_PUSH_BUTTON_EIC_LINE, &eic_line_conf);
	eic_line_set_callback(EIC, GPIO_PUSH_BUTTON_EIC_LINE, eic_callback,
	GPIO_PUSH_BUTTON_EIC_IRQ, 10);
	eic_line_enable(EIC, GPIO_PUSH_BUTTON_EIC_LINE);
}
#endif /* EIC_INTERRUPT_H_ */