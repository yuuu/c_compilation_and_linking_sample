#ifndef QUEUE_H
#define QUEUE_H

typedef struct {
    int read_pos;
    int write_pos;
    int size;
    char* buffer;
} Queue;

Queue* queue_create(int size);
void queue_enqueue(Queue* queue, char value);
char queue_dequeue(Queue* queue);
void queue_destroy(Queue* queue);

#endif /* QUEUE_H */
