
/*

	spi_capture.c

	date: Oct 8, 2025
	author: Myron Lafty

 */

#include "spi_capture.h"		// func declarations
#include "main.h"				// GPIO
#include "stm32l4xx_it.h"		// elapsed
#include <stdint.h>				// int

uint8_t spi_byte = 0;
uint8_t send_flag = 0;

volatile uint32_t elapsed;

void config_spi() {

	LL_TIM_EnableIT_UPDATE(TIM6);
	LL_TIM_EnableCounter(TIM6);

	//LL_SPI_Enable(SPI1);

	__enable_irq(); // allows interrupts to take us out of main
}

uint8_t receive_spi() {

	// send data
	// A0 -> PA_0  M SS
	// A1 -> PA_1	M MOSI
	// A2 -> PA_3	M SCK
	// A3 -> PA_4	LED

	// lsb

	// CPOL = 0, idle low, first edge is a rising edge
	// CPHA = 1, setup on first edge (rising), sample on second edge (falling)

	uint8_t edge_flg = 1; // don't trigger on low until the first edge (rising)


	while ((GPIOB->IDR & (1 << 7)) == 0) { // SS is lo

		if ((GPIOB->IDR & (1 << 5)) != 0) { // SCK is hi

			if (send_flag == 0) {

				elapsed = 0;
				send_flag = 1;
				LL_TIM_EnableCounter(TIM6);
			}

			edge_flg = 0;

			//GPIOA->ODR &= ~(1 << 4); // LED lo
		}
		else { // SCK is lo

			if (edge_flg == 0) {

				// falling edge sample

				edge_flg = 1;

				uint8_t in_bit = (GPIOB->IDR >> 6) & 1; // DATA

				spi_byte <<= 1;
				spi_byte |= (in_bit);
			}
		}
	}

	send_flag = 0;
	LL_TIM_DisableCounter(TIM6);

	return elapsed; // TIM6 runs in ms (1/1000) of a sec, and 10s place should be seconds
}

uint8_t run_spi() {

	return receive_spi();
}
