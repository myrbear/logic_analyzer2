
/*

	spi_send.h

	date: Oct 8, 2025
	author: Myron Lafty

 */

#ifndef SRC_SPI_SEND_H_
#define SRC_SPI_SEND_H_

#include <stdint.h>

#define DATA_SIZE 5

void config_spi();
void send(uint8_t data);
void receive();
void run();

#endif /* SRC_SPI_CAPTURE_H_ */
