
/*

	spi_capture.c

	date: Oct 8, 2025
	author: Myron Lafty

 */

#include "gen_capture.h"
#include "main.h"				// GPIO
#include <stdint.h>				// int

uint8_t last_bits[LINE_COUNT];
uint8_t bit_idx = 0;

uint8_t buffer[LINE_COUNT][LINE_BITS];
uint8_t out_buffer[LINE_COUNT][LINE_BITS];

uint8_t data_full;
uint8_t state;


void read_spi() {

/*
	uint8_t edge_flg = 1; // don't trigger on low until the first edge (rising)

	for (uint8_t = 0; i < LINE_BITS; i++) {

		if (buffer[0][i] == 0) {

			if (buffer[2][i] == 1) {

				edge_flg = 0;
			}

		}
		else {

			uint8_t in_bit = buffer[1][i];

			spi_byte <<= 1;
			spi_byte |= (in_bit);
		}
	}
	*/
}

void interpret() {

	if (data_full) {

		switch (state) {

			case 0:
				break;
			case 1:
				break;
			case 2:
				break;
			case 3:
				break;
			case 4:
				break;
			case 5:
				break;
			case 6:
				break;
		}

		uint8_t edge_detect = 0; 	// falling
		uint8_t ref_line = 0;		// line number to use as reference point
		uint8_t out_idx = -1;
		uint8_t last_bit = 1;		// cs only has zeros, put in a 1 for the "-1" bit
		uint8_t spi_mode = 0;

		// iterating per bit, then per line

		for (uint8_t j = 0; j < LINE_BITS; j++) {

			for (uint8_t i = 0; i < LINE_COUNT; i++) {

				uint8_t bit = buffer[i][j];

				if (i == ref_line) {

					 // this block is only relevant for the reference line, must have at least two signals

					if (edge_detect == 0 && last_bit == 1 && bit == 0 || edge_detect == 1 && last_bit == 0 && bit == 1) {

						// start capture

						out_idx = 0;
					}

					if (edge_detect == 0 && last_bit == 0 && bit == 1 || edge_detect == 1 && last_bit == 1 && bit == 0) {

						// stop capture

						out_idx = -1;
					}

					last_bit = bit;
				}

				if (out_idx != -1) {

					out_buffer[i][out_idx] = bit;
				}
			}

			if (out_idx != -1) {

				out_idx++;

				if (out_idx >= LINE_BITS) {

					out_idx = 0;
				}
			}
		}

		data_full = 0;
	}
}

void receive_general_input() {

	// must always be there before and after an edge on a line
	// A3 -> PA_4	LED

	// this logic detects any edge on any line, and reports the status of all lines at said edge
	// the three bits are sent to a buffer of 16 * 102 bits

	// those bits will then be sent to the spi interpreter in MODE_7
	// modes change by a button press or other

	// the edge detection is based on how fast the edges can be produced
	// they are not uniform or set by this receiver

	uint8_t frvr_line = 2;
	uint8_t bits[LINE_COUNT];

	// cconfigure GPIO bits
	
	bits[0] = (GPIOA->IDR >> 0) & 1; 		// A0, PA_0, LINE_0, M_CS
	bits[1] = (GPIOA->IDR >> 1) & 1;		// A1, PA_1, LINE_1, M_MOSI
	bits[2] = (GPIOA->IDR >> 3) & 1;		// A2, PA_3, LINE_2, M_SCK
	//bits[4] = (GPIOA->IDR >> 4) & 1;

	if (bits[frvr_line] != last_bits[frvr_line]) {

		for (uint8_t j = 0; j < LINE_COUNT; j++) {
		
			last_bits[j] = bits[j];
			buffer[j][bit_idx] = bits[j];
		}

		bit_idx++;
	}

	if (bit_idx == LINE_BITS) {

		bit_idx = 0;
		data_full = 1;
	}

}
