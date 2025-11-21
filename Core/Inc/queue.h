
/*

	queue.h

	date: Oct 22, 2025
	author: Myron Lafty

 */

#ifndef SRC_QUEUE_H_
#define SRC_QUEUE_H_

#define QUEUE_SIZE 102 * 16 + 3

#include <stdint.h>

typedef struct { uint8_t head; uint8_t tail; uint8_t out_data; uint8_t arr[QUEUE_SIZE]; } Queue;

void init_queue(Queue *qptr);
void enqueue(Queue *qptr, uint8_t out_data);
void dequeue(Queue *qptr);

#endif /* SRC_QUEUE_H_ */
