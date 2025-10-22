#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int read_pos;
    int write_pos;
    int size;
    char* buffer;
} Queue;

typedef struct {
    int top;
    int size;
    char* buffer;
} Stack;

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

Stack* stack_create(int size) {
    Stack* stack = malloc(sizeof(Stack));
    stack->top = -1;
    stack->size = size;
    stack->buffer = malloc(size * sizeof(char));
    return stack;
}

void stack_push(Stack* stack, char value) {
    if (stack->top == stack->size - 1) {
        printf("Stack is full\n");
        return;
    }
    stack->buffer[++stack->top] = value;
}

char stack_pop(Stack* stack) {
    if (stack->top == -1) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->buffer[stack->top--];
}

void stack_destroy(Stack* stack) {
    free(stack->buffer);
    free(stack);
}

int main(void) {
    int mode = 0;
    printf("Enter mode (0: Queue or 1: Stack): ");
    scanf("%d", &mode);

    if (mode == 0) {
        printf("Queue Demo\n");

        Queue* queue = queue_create(10);
        for (int i = 0; i < 5; i++) {
            queue_enqueue(queue, 'A' + i);
        }
        for (int i = 0; i < 5; i++) {
            printf("Dequeued: %c\n", queue_dequeue(queue));
        }
        queue_destroy(queue);
    } else {
        printf("Stack Demo\n");

        Stack* stack = stack_create(10);
        for (int i = 0; i < 5; i++) {
            stack_push(stack, 'A' + i);
        }
        for (int i = 0; i < 5; i++) {
            printf("Popped: %c\n", stack_pop(stack));
        }
        stack_destroy(stack);
    }

    return 0;
}
