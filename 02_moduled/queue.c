#include <stdio.h>
#include <stdlib.h>

#include "queue.h"

Queue* queue_create(int size) {
    Queue* queue = malloc(sizeof(Queue));
    queue->read_pos = 0;
    queue->write_pos = 0;
    queue->size = size;
    queue->buffer = malloc(size * sizeof(char));
    return queue;
}

void queue_enqueue(Queue* queue, char value) {
    if ((queue->write_pos + 1) % queue->size == queue->read_pos) {
        printf("Queue is full\n");
        return;
    }
    queue->buffer[queue->write_pos] = value;
    queue->write_pos = (queue->write_pos + 1) % queue->size;
}

char queue_dequeue(Queue* queue) {
    if (queue->read_pos == queue->write_pos) {
        printf("Queue is empty\n");
        return -1;
    }
    char value = queue->buffer[queue->read_pos];
    queue->read_pos = (queue->read_pos + 1) % queue->size;
    return value;
}

void queue_destroy(Queue* queue) {
    free(queue->buffer);
    free(queue);
}
