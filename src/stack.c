#include <stdlib.h>
#include "stack.h"

#define INITIAL_CAPACITY 10

void stack_init(Stack* stack){
    stack->arr = NULL;
    stack->capacity = 0;
    stack->count = 0;
}

static int stack_grow(Stack* stack){
    int new_capacity = stack->capacity == 0 ? INITIAL_CAPACITY : stack->capacity * 2;

    int* tmp = realloc(stack->arr, new_capacity * sizeof(int));
    if(tmp == NULL){
        return -1;
    }
    stack->arr = tmp;
    stack->capacity = new_capacity;

    return 0;
}

int stack_peek(Stack* stack, int* num){
    if(stack->count == 0) return -1;

    *num = stack->arr[stack->count - 1];

    return 0;
}

int stack_push(Stack* stack, int num){
    if(stack->count == stack->capacity){
        if(stack_grow(stack) == -1) return -1;
    }

    stack->arr[stack->count++] = num;
    return 0;
}

int stack_pop(Stack* stack, int* num){
    if(stack->count == 0) return -1;

    stack->count--;
    *num = stack->arr[stack->count];
    return 0;
}

void stack_free(Stack* stack){
    free(stack->arr);
    stack->arr = NULL;

    stack->count = 0;
    stack->capacity = 0;
}
