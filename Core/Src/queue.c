
/*

	queue.c

	date: Oct 22, 2025
	author: Myron Lafty

 */

#include "queue.h"

void init_queue(Queue *qptr) {
	(*qptr).head = 0;
	(*qptr).tail = 0;
	(*qptr).out_data = 0;
}

void enqueue(Queue *qptr, uint8_t in_data) {

	// add to the tail

	if ((*qptr).tail == QUEUE_SIZE - 1) {

		// queue full, do nothing
	}
	else {

		// append data at tail

		(*qptr).arr[(*qptr).tail] = in_data;
		(*qptr).tail++;
	}
}

void dequeue(Queue *qptr) {

	if ((*qptr).head == (*qptr).tail) {

		(*qptr).head = 0;
		(*qptr).tail = 0;
	}
	else {

		// remove at the head

		(*qptr).out_data = (*qptr).arr[(*qptr).head];
		(*qptr).head++;
	}
}
