#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

// Function pointers for queue functions
typedef void* (*queue_create_t)(int);
typedef void (*queue_enqueue_t)(void*, char);
typedef char (*queue_dequeue_t)(void*);
typedef void (*queue_destroy_t)(void*);

// Function pointers for stack functions
typedef void* (*stack_create_t)(int);
typedef void (*stack_push_t)(void*, char);
typedef char (*stack_pop_t)(void*);
typedef void (*stack_destroy_t)(void*);

int main(void) {
    int mode = 0;
    printf("Enter mode (0: Queue or 1: Stack): ");
    scanf("%d", &mode);

    if (mode == 0) {
        printf("Queue Demo (Dynamic Linking)\n");

        void* queue_handle = dlopen("./queue.so", RTLD_LAZY);
        if (!queue_handle) {
            fprintf(stderr, "Error loading queue.so: %s\n", dlerror());
            return 1;
        }

        queue_create_t queue_create_func = (queue_create_t)dlsym(queue_handle, "queue_create");
        queue_enqueue_t queue_enqueue_func = (queue_enqueue_t)dlsym(queue_handle, "queue_enqueue");
        queue_dequeue_t queue_dequeue_func = (queue_dequeue_t)dlsym(queue_handle, "queue_dequeue");
        queue_destroy_t queue_destroy_func = (queue_destroy_t)dlsym(queue_handle, "queue_destroy");

        if (!queue_create_func || !queue_enqueue_func || !queue_dequeue_func || !queue_destroy_func) {
            fprintf(stderr, "Error getting queue functions: %s\n", dlerror());
            dlclose(queue_handle);
            return 1;
        }

        void* queue = queue_create_func(10);
        for (int i = 0; i < 5; i++) {
            queue_enqueue_func(queue, 'A' + i);
        }
        for (int i = 0; i < 5; i++) {
            printf("Dequeued: %c\n", queue_dequeue_func(queue));
        }
        queue_destroy_func(queue);
        dlclose(queue_handle);

    } else {
        printf("Stack Demo (Dynamic Linking)\n");

        void* stack_handle = dlopen("./stack.so", RTLD_LAZY);
        if (!stack_handle) {
            fprintf(stderr, "Error loading stack.so: %s\n", dlerror());
            return 1;
        }

        stack_create_t stack_create_func = (stack_create_t)dlsym(stack_handle, "stack_create");
        stack_push_t stack_push_func = (stack_push_t)dlsym(stack_handle, "stack_push");
        stack_pop_t stack_pop_func = (stack_pop_t)dlsym(stack_handle, "stack_pop");
        stack_destroy_t stack_destroy_func = (stack_destroy_t)dlsym(stack_handle, "stack_destroy");

        if (!stack_create_func || !stack_push_func || !stack_pop_func || !stack_destroy_func) {
            fprintf(stderr, "Error getting stack functions: %s\n", dlerror());
            dlclose(stack_handle);
            return 1;
        }

        void* stack = stack_create_func(10);
        for (int i = 0; i < 5; i++) {
            stack_push_func(stack, 'A' + i);
        }
        for (int i = 0; i < 5; i++) {
            printf("Popped: %c\n", stack_pop_func(stack));
        }
        stack_destroy_func(stack);
        dlclose(stack_handle);
    }

    return 0;
}