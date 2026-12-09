#ifndef STRUCT_H
#define STRUCT_H

typedef struct {
    int *arr;
    int capacity;
    int count;
} Stack;

void stack_init(Stack* stack);
int stack_peek(Stack* stack, int* num);
int stack_push(Stack* stack, int num);
int stack_pop(Stack* stack, int* num);
void stack_free(Stack* stack);
#endif
