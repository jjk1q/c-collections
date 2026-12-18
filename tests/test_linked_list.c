#include <assert.h>
#include <stdio.h>
#include "linked_list.h"

static void check_list(Linked_list* list, const int* expected, int n) {
    assert(linked_list_count(list) == n);

    if (n == 0) {
        assert(list->head == NULL);
        assert(list->last == NULL);
        return;
    }

    assert(list->head != NULL && list->last != NULL);
    assert(list->head->prev == NULL);
    assert(list->last->next == NULL);

    Node* curr = list->head;
    for (int i = 0; i < n; i++) {
        assert(curr != NULL);
        assert(curr->num == expected[i]);
        if (i + 1 < n) assert(curr->next->prev == curr);
        curr = curr->next;
    }
    assert(curr == NULL);

    curr = list->last;
    for (int i = n - 1; i >= 0; i--) {
        assert(curr != NULL);
        assert(curr->num == expected[i]);
        curr = curr->prev;
    }
    assert(curr == NULL);
}

static void test_empty(void) {
    Linked_list list;
    linked_list_init(&list);
    int value = 12345;

    check_list(&list, NULL, 0);
    assert(linked_list_get_first(&list, &value) == -1);
    assert(linked_list_get_last(&list, &value) == -1);
    assert(value == 12345);
    assert(linked_list_remove_first(&list) == -1);
    assert(linked_list_remove_last(&list) == -1);
    assert(linked_list_remove(&list, 1) == -1);
    assert(linked_list_contains(&list, 1) == 0);

    linked_list_free(&list);
    printf("ok  test_empty\n");
}

static void test_add_first(void) {
    Linked_list list;
    linked_list_init(&list);

    linked_list_add_first(&list, 3);
    check_list(&list, (int[]){3}, 1);
    linked_list_add_first(&list, 2);
    linked_list_add_first(&list, 1);
    check_list(&list, (int[]){1, 2, 3}, 3);

    linked_list_free(&list);
    printf("ok  test_add_first\n");
}

static void test_add_last(void) {
    Linked_list list;
    linked_list_init(&list);

    linked_list_add_last(&list, 1);
    check_list(&list, (int[]){1}, 1);
    linked_list_add_last(&list, 2);
    linked_list_add_last(&list, 3);
    check_list(&list, (int[]){1, 2, 3}, 3);

    linked_list_free(&list);
    printf("ok  test_add_last\n");
}

static void test_add_mixed(void) {
    Linked_list list;
    linked_list_init(&list);

    linked_list_add_last(&list, 3);
    linked_list_add_first(&list, 2);
    linked_list_add_last(&list, 4);
    linked_list_add_first(&list, 1);
    check_list(&list, (int[]){1, 2, 3, 4}, 4);

    int value;
    assert(linked_list_get_first(&list, &value) == 0 && value == 1);
    assert(linked_list_get_last(&list, &value) == 0 && value == 4);

    linked_list_free(&list);
    printf("ok  test_add_mixed\n");
}

static void test_remove_first_last(void) {
    Linked_list list;
    linked_list_init(&list);
    for (int i = 1; i <= 4; i++) linked_list_add_last(&list, i);

    assert(linked_list_remove_first(&list) == 0);
    check_list(&list, (int[]){2, 3, 4}, 3);
    assert(linked_list_remove_last(&list) == 0);
    check_list(&list, (int[]){2, 3}, 2);
    assert(linked_list_remove_first(&list) == 0);
    check_list(&list, (int[]){3}, 1);
    assert(linked_list_remove_last(&list) == 0);
    check_list(&list, NULL, 0);
    assert(linked_list_remove_first(&list) == -1);

    linked_list_add_first(&list, 7);
    check_list(&list, (int[]){7}, 1);
    assert(linked_list_remove_first(&list) == 0);
    check_list(&list, NULL, 0);

    linked_list_free(&list);
    printf("ok  test_remove_first_last\n");
}

static void test_contains(void) {
    Linked_list list;
    linked_list_init(&list);
    for (int i = 1; i <= 5; i++) linked_list_add_last(&list, i * 10);

    assert(linked_list_contains(&list, 10) == 1);
    assert(linked_list_contains(&list, 30) == 1);
    assert(linked_list_contains(&list, 50) == 1);
    assert(linked_list_contains(&list, 99) == 0);

    linked_list_free(&list);
    printf("ok  test_contains\n");
}

static void test_remove_value(void) {
    Linked_list list;
    linked_list_init(&list);
    for (int i = 1; i <= 5; i++) linked_list_add_last(&list, i);

    assert(linked_list_remove(&list, 3) == 0);
    check_list(&list, (int[]){1, 2, 4, 5}, 4);
    assert(linked_list_remove(&list, 1) == 0);
    check_list(&list, (int[]){2, 4, 5}, 3);
    assert(linked_list_remove(&list, 5) == 0);
    check_list(&list, (int[]){2, 4}, 2);
    assert(linked_list_remove(&list, 42) == -1);
    check_list(&list, (int[]){2, 4}, 2);
    assert(linked_list_remove(&list, 2) == 0);
    assert(linked_list_remove(&list, 4) == 0);
    check_list(&list, NULL, 0);

    linked_list_free(&list);
    printf("ok  test_remove_value\n");
}

static void test_remove_duplicates(void) {
    Linked_list list;
    linked_list_init(&list);
    int data[] = {7, 1, 7, 2, 7};
    for (int i = 0; i < 5; i++) linked_list_add_last(&list, data[i]);

    assert(linked_list_remove(&list, 7) == 0);
    check_list(&list, (int[]){1, 7, 2, 7}, 4);
    assert(linked_list_remove(&list, 7) == 0);
    check_list(&list, (int[]){1, 2, 7}, 3);
    assert(linked_list_remove(&list, 7) == 0);
    check_list(&list, (int[]){1, 2}, 2);
    assert(linked_list_remove(&list, 7) == -1);

    linked_list_free(&list);
    printf("ok  test_remove_duplicates\n");
}

static void test_many_elements(void) {
    Linked_list list;
    linked_list_init(&list);
    const int N = 100000;
    int value;

    for (int i = 0; i < N; i++) assert(linked_list_add_last(&list, i) == 0);
    assert(linked_list_count(&list) == N);
    for (int i = 0; i < N / 2; i++) {
        assert(linked_list_get_first(&list, &value) == 0 && value == i);
        assert(linked_list_remove_first(&list) == 0);
    }
    for (int i = N - 1; i >= N / 2; i--) {
        assert(linked_list_get_last(&list, &value) == 0 && value == i);
        assert(linked_list_remove_last(&list) == 0);
    }
    check_list(&list, NULL, 0);

    linked_list_free(&list);
    printf("ok  test_many_elements\n");
}

static void test_reuse_after_free(void) {
    Linked_list list;
    linked_list_init(&list);
    for (int i = 0; i < 10; i++) linked_list_add_last(&list, i);

    linked_list_free(&list);
    check_list(&list, NULL, 0);

    linked_list_add_first(&list, 2);
    linked_list_add_first(&list, 1);
    check_list(&list, (int[]){1, 2}, 2);

    linked_list_free(&list);
    linked_list_free(&list);
    printf("ok  test_reuse_after_free\n");
}

int main(void) {
    test_empty();
    test_add_first();
    test_add_last();
    test_add_mixed();
    test_remove_first_last();
    test_contains();
    test_remove_value();
    test_remove_duplicates();
    test_many_elements();
    test_reuse_after_free();
    printf("\nAll linked list tests passed\n");
    return 0;
}
