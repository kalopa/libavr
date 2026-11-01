/*
 * Copyright (c) 2007-26, Kalopa Robotics Limited.  All rights reserved.
 *
 * This is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2, or (at your option)
 * any later version.  It is distributed in the hope that it will be
 * useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this product; see the file COPYING.  If not, write to the
 * Free Software Foundation, 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * ABSTRACT
 * Run an analog conversion and return the result. Whatever the chip,
 * the result is 12 bits (0-4095) against the supply voltage, so code
 * using it doesn't care which AVR it's on. The ATmega's 10-bit result
 * is shifted up to match (0-4092, in steps of four).
 */
#include <stdio.h>
#include <avr/io.h>

#include "libavr.h"

#if defined(__AVR_XMEGA__)
/*
 * The tinyAVR 2-series ADC0 (ATtiny1626 etc.). Take a single 12-bit
 * reading against VDD. The ADC clock is the system
 * clock / 16 (1.25MHz at 20MHz). TIMEBASE wants at least 1us worth
 * of system clocks; 20 covers anything up to 20MHz. A longer sample
 * time copes with higher impedance sources (a voltage divider, say).
 *
 * NOTE: tinyAVR 0/1-series parts have a different ADC and need their
 * own version of this.
 */
int
analog_read(int portno)
{
	ADC0.CTRLA = ADC_ENABLE_bm;
	ADC0.CTRLB = ADC_PRESC_DIV16_gc;
	ADC0.CTRLC = ADC_REFSEL_VDD_gc | (20 << ADC_TIMEBASE_gp);
	ADC0.CTRLE = 16;
	ADC0.MUXPOS = portno & 0x3f;
	ADC0.INTFLAGS = ADC_RESRDY_bm;
	ADC0.COMMAND = ADC_MODE_SINGLE_12BIT_gc | ADC_START_IMMEDIATE_gc;
	while ((ADC0.INTFLAGS & ADC_RESRDY_bm) == 0)
		;
	return((int )ADC0.RESULT);
}
#else
/*
 * Read the given ADC channel against AVcc. The ADC is only 10 bits, so
 * shift it up to 12 (see above).
 */
int
analog_read(int portno)
{
	ADMUX = (1<<REFS0)|(portno & 0xf);
	ADCSRA = (1<<ADEN)|(1<<ADSC)|(1<<ADIF)|(1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0);
	while ((ADCSRA & (1<<ADIF)) == 0)
		;
	return(ADC << 2);
}
#endif
