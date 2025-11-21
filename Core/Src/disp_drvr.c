
/*
 * 		disp_drvr.c
 *
 *  	Created on: Nov 18, 2025
 *      Author: mzlaf
 */

#include <stdint.h>
#include <main.h>


uint8_t rows[3][2] = {

	  { 1, 4 }, // PB_4
	  { 1, 0 }, // PA_12
	  { 0, 1 }, // PA_1
};

uint8_t rows1[3][2] = {

	  { 0, 4 }, // PA_4
	  { 0, 7 }, // PA_7
	  { 0, 8 }, // PA_8
};

uint8_t font[10][3][5] = {

	  {
		  { 1, 1, 1, 1, 1 },
		  { 1, 0, 0, 0, 1 },
		  { 1, 1, 1, 1, 1 }
	  },
	  {
		  { 1, 0, 0, 1, 0 },
		  { 1, 1, 1, 1, 1 },
		  { 1, 0, 0, 0, 0 }
	  },
	  {
		  { 1, 1, 0, 0, 1 },
		  { 1, 0, 1, 0, 1 },
		  { 1, 0, 1, 1, 0 }
	  },
	  {
		  { 1, 0, 0, 0, 1 },
		  { 1, 0, 1, 0, 1 },
		  { 1, 1, 1, 1, 0 }
	  },
	  {
		  { 0, 0, 1, 1, 1 },
		  { 0, 0, 1, 0, 0 },
		  { 1, 1, 1, 1, 1 }
	  },
	  {
		  { 1, 0, 1, 1, 1 },
		  { 1, 0, 1, 0, 1 },
		  { 0, 1, 1, 0, 1 }
	  },
	  {
		  { 0, 1, 1, 1, 1 },
		  { 1, 0, 1, 0, 1 },
		  { 1, 1, 1, 0, 1 }
	  },
	  {
		  { 0, 0, 0, 0, 1 },
		  { 0, 0, 0, 0, 1 },
		  { 1, 1, 1, 1, 1 }
	  },
	  {
		  { 1, 1, 1, 1, 1 },
		  { 1, 0, 1, 0, 1 },
		  { 1, 1, 1, 1, 1 }
	  },
	  {
		  { 0, 0, 1, 1, 1 },
		  { 0, 0, 1, 0, 1 },
		  { 1, 1, 1, 1, 1 }
	  }
};

uint8_t cols[5][2] = {

	  { 0, 0 }, 	// PA_0
	  { 0, 3 }, 	// PA_3
	  { 0, 11 }, 	// PA_11
	  { 0, 9 }, 	// PA_9
	  { 0, 10 }, 	// PA_10
};

void display(uint32_t num, uint8_t myrows[3][2], uint8_t offrows[3][2]){

	for (uint8_t i = 0; i < 3; i++) {

		for (uint8_t j = 0; j < 3; j++) {

			int thisRowReg = myrows[j][0];
			int thisRowRegNum = myrows[j][1];

			int offRowReg = offrows[j][0];
			int offrowRegNum = offrows[j][1];

			if (offRowReg == 0) {

				GPIOA->ODR &= ~(1 << offrowRegNum);
			}
			else if (offRowReg == 1) {

				GPIOB->ODR &= ~(1 << offrowRegNum);
			}

			if (i == j) {
				// on (hi to row / anode)
				if (thisRowReg == 0) {

					GPIOA->ODR |= (1 << thisRowRegNum);
				}
				else if (thisRowReg == 1) {

					GPIOB->ODR |= (1 << thisRowRegNum);
				}
			}
			else {

				// off (lo to row / anode)

				if (thisRowReg == 0) {

					GPIOA->ODR &= ~(1 << thisRowRegNum);
				}
				else if (thisRowReg == 1) {

					GPIOB->ODR &= ~(1 << thisRowRegNum);
				}
			}
		}

		//

		for (uint8_t j = 0; j < 5; j++) {

			int pixelOn = font[num][i][j];
			int reg = cols[j][0];
			int regNum = cols[j][1];

			if (pixelOn == 1) {

				// on (lo to col / cathode)

				if (reg == 0) {

					GPIOA->ODR &= ~(1 << regNum);
				}
				else if (reg == 1) {

					GPIOB->ODR &= ~(1 << regNum);
				}
			}
			else if (pixelOn == 0) {

				// off (hi to col / cathode)

				if (reg == 0) {

					GPIOA->ODR |= (1 << regNum);
				}
				else if (reg == 1) {

					GPIOB->ODR |= (1 << regNum);
				}
			}
		}

		for (uint32_t k = 0; k < 1234; k++) {
		}
	}
}

void print(uint32_t num){

	for (uint8_t freq = 0; freq < 40; freq++) {

	  display(num / 10, rows, rows1);
	  display(num % 10, rows1, rows);
	}
}
