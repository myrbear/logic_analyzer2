
/*

	spi_capture.h

	date: Oct 8, 2025
	author: Myron Lafty

 */

#ifndef SRC_SPI_CAPTURE_H_
#define SRC_SPI_CAPTURE_H_

#include <stdint.h>

void config_spi();
uint8_t receive_spi();
uint8_t run_spi();

#endif /* SRC_SPI_CAPTURE_H_ */
