#include <stdlib.h>
#include "linked_list.h"

void linked_list_init(Linked_list* linked_list){
    linked_list->head = NULL;
    linked_list->last = NULL;
    linked_list->count = 0;
}

static Node* node_init(int n){
    Node* node = malloc(sizeof(Node));
    if(node == NULL) return NULL;

    node->num = n;
    node->next = NULL;
    node-> prev = NULL;

    return node;
}

int linked_list_add_first(Linked_list* linked_list, int n){
    Node* node = node_init(n);
    if(node == NULL) return -1;

    if(linked_list->head == NULL){
        linked_list->last = node;
    }
    else{
        linked_list->head->prev = node;
        node->next = linked_list->head;
    }
    linked_list->head = node;
    linked_list->count++;

    return 0;
}

int linked_list_add_last(Linked_list* linked_list, int n){
    Node* node = node_init(n);
    if(node == NULL) return -1;

    if(linked_list->head == NULL){
        linked_list->head = node;
    }
    else{
        linked_list->last->next = node;
        node->prev = linked_list->last;
    }

    linked_list->last = node;
    linked_list->count++;

    return 0;
}

int linked_list_remove_first(Linked_list* linked_list){
    if(linked_list->count == 0) return -1;

    Node* tmp = linked_list->head;
    if(linked_list-> count == 1){
        linked_list->last = NULL;
        linked_list->head = NULL;
    }
    else{
        linked_list->head = tmp->next;
        tmp->next->prev = NULL;
    }

    free(tmp);
    linked_list->count--;

    return 0;
}

int linked_list_remove_last(Linked_list* linked_list){
    if(linked_list->count == 0) return -1;

    Node*tmp = linked_list->last;
    if(linked_list->count == 1){
        linked_list->last = NULL;
        linked_list->head = NULL;
    }
    else{
        linked_list->last = tmp->prev;
        tmp->prev->next = NULL;
    }

    free(tmp);
    linked_list->count--;

    return 0;
}


int linked_list_count(Linked_list* linked_list){
    return linked_list->count;
}

int linked_list_get_first(Linked_list* linked_list, int * out){
    if(linked_list->count == 0) return -1;

    *out = linked_list->head->num;

    return 0;
}

int linked_list_get_last(Linked_list* linked_list, int* out){
    if(linked_list->count == 0) return -1;

    *out = linked_list->last->num;

    return 0;
}

int linked_list_contains(Linked_list* linked_list, int n){
    Node* curr = linked_list->head;

    while(curr != NULL){
        if(curr->num == n) return 1;
        curr = curr->next;
    }

    return 0;
}

int linked_list_remove(Linked_list* linked_list, int value){
    if(linked_list->count == 0) return -1;

    Node* curr = linked_list->head;
    while(curr != NULL){
        if(curr->num == value){
            if(curr == linked_list->head){
                return linked_list_remove_first(linked_list);
            }
            else if(curr == linked_list->last){
                return linked_list_remove_last(linked_list);
            }
            else{
                curr->prev->next = curr->next;
                curr->next->prev = curr->prev;
                free(curr);
                linked_list->count--;

                return 0;
            }
        }
        curr = curr->next;
    }

    return -1;
}

void linked_list_free(Linked_list* linked_list){
    Node* curr = linked_list->head;
    while(curr != NULL){
        Node* temp = curr->next;
        free(curr);
        curr = temp;
    }

    linked_list->head = NULL;
    linked_list->last = NULL;
    linked_list->count = 0;
}
