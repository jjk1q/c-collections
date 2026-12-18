#include <assert.h>
#include <stdio.h>
#include "queue.h"


static void test_empty(void) {
    Queue q;
    queue_init(&q);
    int value = 12345;

    assert(queue_count(&q) == 0);
    assert(queue_dequeue(&q, &value) == -1);
    assert(queue_peek(&q, &value) == -1);
    assert(value == 12345);

    queue_free(&q);
    printf("ok  test_empty\n");
}

static void test_fifo_order(void) {
    Queue q;
    queue_init(&q);
    int value;

    for (int i = 1; i <= 5; i++) {
        assert(queue_enqueue(&q, i) == 0);
    }
    assert(queue_count(&q) == 5);

    for (int i = 1; i <= 5; i++) {
        assert(queue_dequeue(&q, &value) == 0);
        assert(value == i);
    }
    assert(queue_count(&q) == 0);
    assert(queue_dequeue(&q, &value) == -1);

    queue_free(&q);
    printf("ok  test_fifo_order\n");
}

static void test_peek_does_not_remove(void) {
    Queue q;
    queue_init(&q);
    int value;

    queue_enqueue(&q, 7);
    queue_enqueue(&q, 8);

    assert(queue_pick(&q, &value) == 0 && value == 7);
    assert(queue_pick(&q, &value) == 0 && value == 7);
    assert(queue_count(&q) == 2);

    queue_dequeue(&q, &value);
    assert(queue_pick   (&q, &value) == 0 && value == 8);

    queue_free(&q);
    printf("ok  test_peek_does_not_remove\n");
}


static void test_wraparound(void) {
    Queue q;
    queue_init(&q);
    int value;

    for (int i = 0; i < 8; i++) queue_enqueue(&q, i);
    for (int i = 0; i < 6; i++) {
        queue_dequeue(&q, &value);
        assert(value == i);
    }
    for (int i = 8; i < 14; i++) queue_enqueue(&q, i);

    assert(queue_count(&q) == 8);
    for (int i = 6; i < 14; i++) {
        assert(queue_dequeue(&q, &value) == 0);
        assert(value == i);
    }
    assert(queue_count(&q) == 0);

    queue_free(&q);
    printf("ok  test_wraparound\n");
}


static void test_grow_when_wrapped(void) {
    Queue q;
    queue_init(&q);
    int value;
    int next_in = 0, next_out = 0;


    for (int round = 0; round < 6; round++) {
        for (int i = 0; i < 15 + round * 7; i++) {
            assert(queue_enqueue(&q, next_in++) == 0);
        }
        for (int i = 0; i < 9 + round * 3; i++) {
            assert(queue_dequeue(&q, &value) == 0);
            assert(value == next_out++);
        }
        assert(queue_count(&q) == next_in - next_out);
    }
    while (queue_dequeue(&q, &value) == 0) {
        assert(value == next_out++);
    }
    assert(next_out == next_in);

    queue_free(&q);
    printf("ok  test_grow_when_wrapped\n");
}

static void test_many_elements(void) {
    Queue q;
    queue_init(&q);
    int value;
    const int N = 100000;

    for (int i = 0; i < N; i++) assert(queue_enqueue(&q, i) == 0);
    assert(queue_count(&q) == N);
    for (int i = 0; i < N; i++) {
        assert(queue_dequeue(&q, &value) == 0);
        assert(value == i);
    }
    assert(queue_count(&q) == 0);

    queue_free(&q);
    printf("ok  test_many_elements\n");
}

static void test_reuse_after_free(void) {
    Queue q;
    queue_init(&q);
    int value;

    for (int i = 0; i < 20; i++) queue_enqueue(&q, i);
    queue_free(&q);
    assert(queue_count(&q) == 0);
    assert(queue_dequeue(&q, &value) == -1);

    for (int i = 100; i < 125; i++) assert(queue_enqueue(&q, i) == 0);
    for (int i = 100; i < 125; i++) {
        assert(queue_dequeue(&q, &value) == 0);
        assert(value == i);
    }

    queue_free(&q);
    queue_free(&q);
    printf("ok  test_reuse_after_free\n");
}

int main(void) {
    test_empty();
    test_fifo_order();
    test_peek_does_not_remove();
    test_wraparound();
    test_grow_when_wrapped();
    test_many_elements();
    test_reuse_after_free();
    printf("\nAll queue tests passed\n");
    return 0;
}
