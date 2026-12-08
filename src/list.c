#include <stdlib.h>
#include "list.h"

#define INITIAL_CAPACITY 10

void list_init(List *list){
    list->arr = NULL;

    list->capacity = 0;
    list->count = 0;
}

static int list_grow(List* list){
    int new_capacity = list->capacity == 0 ? INITIAL_CAPACITY : list->capacity * 2;

    int *tmp = realloc(list->arr, (new_capacity) * sizeof(int));
    if(tmp == NULL){
        return -1;
    }
    list->arr = tmp;
    list->capacity = new_capacity;

    return 0;
}

int list_add(List *list, int n){
    if(list->count == list->capacity){
        if(list_grow(list) != 0) return -1;
    }
    list->arr[list->count] = n;
    list->count++;
    return 0;
}
static int list_valid_index(List* list, int index){
    if(index >= list->count || index < 0) return 0;
    return 1;
}
int list_remove(List *list, int index){
    if(!list_valid_index(list, index)) return -1;
    for(int i = index; i < list->count - 1; i++){
            list->arr[i] = list->arr[i + 1];
    }
    list->count--;
    return 0;
}

int list_insert(List *list, int index, int n){
    if(index > list->count || index < 0) return -1;
    if(list->count == list->capacity){
        if(list_grow(list) != 0) return -1;
    }
    for(int i = list->count - 1; i >= index; i--){
            list->arr[i + 1] = list->arr[i];
    }
    list->arr[index] = n;
    list->count++;

    return 0;
}

int list_get(List *list, int index, int* out){
    if(!list_valid_index(list, index)) return -1;

    *out = list->arr[index];
    return 0;
}

int list_set(List *list, int index, int value){
    if(!list_valid_index(list, index)) return -1;

    list->arr[index] = value;
    return 0;
}

void list_free(List* list){
    free(list->arr);
    list->arr = NULL;
    list->count = 0;
    list->capacity = 0;
}

int list_count(List *list){
    return list->count;
}




