
/*

	spi_send.c

	date: Oct 8, 2025
	author: Myron Lafty

 */

#include <spi_send.h>
#include "main.h"
#include "stm32l4xx_it.h"
#include <stdlib.h>

uint8_t send_idx = 0;
uint8_t data[DATA_SIZE] = { 2, 4, 8, 16, 32 };
volatile int8_t heartbeat = 0;

void config_spi() {

	LL_TIM_EnableIT_UPDATE(TIM6);
	LL_TIM_EnableCounter(TIM6);

	//LL_SPI_Enable(SPI1);

	__enable_irq(); // allows interrupts to take us out of main
}

void delay() {

	for (volatile uint32_t j = 0; j < 1000000; j++) {

		if (heartbeat == 1) {

			heartbeat = 0;
			break;
		}
	}
}

void send_ctr() {
}

void send(uint8_t data) {

	// send data
	// A0 -> PA_0  M SS
	// A1 -> PA_1	M MOSI
	// A2 -> PA_3	M SCK
	// A3 -> PA_4	S SS
	// A4 -> PA_5	S MOSI
	// A5 -> PA_6  S SCK

	// lsb

	// CPOL = 0, idle low, first edge is a rising edge
	// CPHA = 1, setup on first edge (rising), sample on second edge (falling)

	GPIOA->ODR &= ~(1 << 3); // SCK lo	IDLE LO
	GPIOA->ODR &= ~(1 << 0); // SS lo

	for (uint8_t i = 0; i < 10; i++) {

		delay();
	}

	for (uint8_t i = 0; i < 8; i++) {

		// 24 - 00011000
		// get ith bit, say 3rd bit
		// 00011000 >> 3
		// 00000011 then & 00000001
		// 00000001

		uint8_t b = (data >> (7 - i)) & 1;

		if (b) {

			GPIOA->ODR |= (1 << 1); // data hi
		}
		else {

			GPIOA->ODR &= ~(1 << 1); // data lo
		}

		GPIOA->ODR |= (1 << 3); // SCK hi RISING EDGE

		delay();

		GPIOA->ODR &= ~(1 << 3); // SCK lo FALLING EDGE

		delay();
	}

	GPIOA->ODR |= (1 << 0); // SS hi

	for (uint8_t i = 0; i < 10; i++) {

		delay();
	}
}

void run() {

	send(11);

	send_idx++;

	if (send_idx >= DATA_SIZE) {

		send_idx = 0;
	}
}
