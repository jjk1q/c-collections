#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct Node {
    int num;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct {
    Node* head;
    Node* last;
    int count;
} Linked_list;

void linked_list_init(Linked_list* linked_list);
int  linked_list_add_first(Linked_list* linked_list, int n);
int  linked_list_add_last(Linked_list* linked_list, int n);
int  linked_list_remove_first(Linked_list* linked_list);
int  linked_list_remove_last(Linked_list* linked_list);
int  linked_list_remove(Linked_list* linked_list, int value);
int  linked_list_get_first(Linked_list* linked_list, int* out);
int  linked_list_get_last(Linked_list* linked_list, int* out);
int  linked_list_contains(Linked_list* linked_list, int n);
int  linked_list_count(Linked_list* linked_list);
void linked_list_free(Linked_list* linked_list);

#endif
