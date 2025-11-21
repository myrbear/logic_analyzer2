/*
 * disp_drvr.h
 *
 *  Created on: Nov 18, 2025
 *      Author: mzlaf
 */

#ifndef INC_DISP_DRVR_H_
#define INC_DISP_DRVR_H_

#include <stdint.h>

void display(uint32_t num, uint8_t myrows[3][2], uint8_t offrows[3][2]);
void print(uint32_t num);


#endif /* INC_DISP_DRVR_H_ */
