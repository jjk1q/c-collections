#include <stdio.h>
#include "list.h"
#include "stack.h"

static void print_list(const char *label, List *list) {
    printf("%s: ", label);
    int value;
    for (int i = 0; i < list_count(list); i++) {
        list_get(list, i, &value);
        printf("%d ", value);
    }
    printf("\n");
}

void test_list(void) {
    List list;
    list_init(&list);

    for (int i = 1; i <= 5; i++) {
        list_add(&list, i);
    }
    print_list("add", &list);                 // 1 2 3 4 5

    list_insert(&list, 0, 10);                // в начало
    list_insert(&list, 3, 20);                // в середину
    list_insert(&list, 7, 30);                // в конец (count = 7)
    print_list("insert", &list);              // 10 1 2 20 3 4 5 30

    list_remove(&list, 0);                    // первый
    list_remove(&list, 2);                    // из середины
    list_remove(&list, 5);                    // последний
    print_list("remove", &list);              // 1 2 3 4 5

    list_set(&list, 0, 100);
    print_list("set", &list);                 // 100 2 3 4 5

    int value;
    if (list_get(&list, 4, &value) == 0) {
        printf("get(4): %d\n", value);        // 5
    }

    // неверные индексы, все должны вернуть -1
    printf("invalid get: %d\n", list_get(&list, 5, &value));
    printf("invalid insert: %d\n", list_insert(&list, 7, 1));
    printf("invalid remove: %d\n", list_remove(&list, -1));
    printf("invalid set: %d\n", list_set(&list, 5, 1));

    // рост: добиваем до 20 элементов
    for (int i = 6; i <= 20; i++) {
        list_add(&list, i);
    }
    printf("count: %d\n", list_count(&list)); // 20
    print_list("grow", &list);

    list_free(&list);
}

void test_stack(void) {
    Stack stack;
    stack_init(&stack);

    for (int i = 1; i <= 15; i++) {
        stack_push(&stack, i);
    }

    int value;
    if (stack_peek(&stack, &value) == 0) {
        printf("peek: %d\n", value);
    }

    printf("pop: ");
    while (stack_pop(&stack, &value) == 0) {
        printf("%d ", value);
    }
    printf("\n");

    printf("pop on empty: %d\n", stack_pop(&stack, &value));
    printf("peek on empty: %d\n", stack_peek(&stack, &value));

    stack_free(&stack);
}

int main(void) {
    test_stack();
    test_list();
}
