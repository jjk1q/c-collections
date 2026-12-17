#include <stdlib.h>
#include "queue.h"

#define INITIAL_CAPACITY 10

void queue_init(Queue* queue){
    queue->arr = NULL;
    queue-> capacity = 0;
    queue->count = 0;
    queue->head = 0;
}

static int queue_grow(Queue* queue){
    int new_capacity = queue->capacity == 0 ? INITIAL_CAPACITY : queue->capacity * 2;

    int* tmp = malloc(new_capacity * sizeof(int));
    if(tmp == NULL){
        return -1;
    }

    for(int i = 0; i < queue->count; i++){
        int index = (queue->head + i) % queue->capacity;
        tmp[i] = queue->arr[index];
    }

    free(queue->arr);
    queue->arr = tmp;

    queue->capacity = new_capacity;
    queue->head = 0;

    return 0;
}

int queue_enqueue(Queue* queue, int n){
    if(queue->count == queue->capacity) if(queue_grow(queue)!= 0) return -1;

    queue->arr[(queue->head + queue->count) % queue->capacity] = n;
    queue->count++;

    return 0;
}

int queue_dequeue(Queue* queue, int *out){
    if(queue->count == 0) return -1;

    *out = queue->arr[queue->head];
    queue->head = (queue->head + 1) % queue->capacity;

    queue->count--;

    return 0;
}

int queue_pick(Queue* queue, int *out){
    if(queue->count == 0) return -1;

    *out = queue->arr[queue->head];
    return 0;
}

int queue_count(Queue* queue) { return queue->count; }


void queue_free(Queue* queue){
    free(queue->arr);
    queue->arr = NULL;
    queue-> capacity = 0;
    queue->count = 0;
    queue->head = 0;
}
