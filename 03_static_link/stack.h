
#ifndef STACK_H
#define STACK_H

typedef struct {
    int top;
    int size;
    char* buffer;
} Stack;

Stack* stack_create(int size);
void stack_push(Stack* stack, char value);
char stack_pop(Stack* stack);
void stack_destroy(Stack* stack);

#endif /* STACK_H */
