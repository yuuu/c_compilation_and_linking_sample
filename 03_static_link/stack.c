#include <stdio.h>
#include <stdlib.h>

#include "stack.h"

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
