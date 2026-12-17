#ifndef QUEUE_H
#define QUEUE_H

typedef struct{
    int* arr;
    int count;
    int capacity;
    int head;
} Queue;

void queue_init(Queue* queue);
int queue_enqueue(Queue* queue, int n);
int queue_dequeue(Queue* queue, int* out);
int queue_pick(Queue* queue, int *out);
int queue_count(Queue* queue);
void queue_free(Queue* queue);

#endif



