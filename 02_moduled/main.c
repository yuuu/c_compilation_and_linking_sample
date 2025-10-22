#include <stdio.h>

#include "queue.h"
#include "stack.h"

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
