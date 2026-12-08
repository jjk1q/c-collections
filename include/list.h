#ifndef LIST_H
#define LIST_H

typedef struct {
    int *arr;
    int capacity;
    int count;
} List;

void list_init(List *list);
int  list_add(List *list, int n);
int  list_insert(List *list, int index, int n);
int  list_remove(List *list, int index);
int  list_get(List *list, int index, int *out);
int  list_set(List *list, int index, int value);
int  list_count(List *list);
void list_free(List *list);

#endif
