#include <stdio.h>
#include "list.h"


int main(void){
    List list;
    list_init(&list);

    list_add(&list, 1);
    list_add(&list, 2);
    list_add(&list, 3);
    list_add(&list, 4);

    list_insert(&list, 0, 10);   // в начало
    list_insert(&list, 3, 20);   // в середину
    list_insert(&list, 6, 30);   // в конец

    list_remove(&list, 0);       // первый
    list_remove(&list, 2);       // из середины
    list_remove(&list, 4);

    printf("count = %d\n", list.count);

    int value;
    if (list_get(&list, 2, &value) == 0) {
        printf("%d\n", value);
    }


    for (int i = 0; i < list.count; i++) {
        printf("%d ", list.arr[i]);
    }

    list_free(&list);
}
