/*
 * Simple tests for the custom malloc allocator.
 * Compile: gcc -o test test.c mymalloc.c block.c
 * Run: ./test
 */
#include "mymalloc.h"
#include <stdio.h>
#include <string.h>

static int tests_run = 0;
static int tests_passed = 0;

#define ASSERT(cond, msg) do { \
    tests_run++; \
    if (cond) { tests_passed++; printf("  PASS: %s\n", msg); } \
    else { printf("  FAIL: %s\n", msg); } \
} while (0)

static void test_malloc_zero(void) {
    printf("\n--- test_malloc_zero ---\n");
    void *p = malloc(0);
    ASSERT(p == NULL, "malloc(0) returns NULL");
}

static void test_malloc_basic(void) {
    printf("\n--- test_malloc_basic ---\n");
    char *p = (char *)malloc(32);
    ASSERT(p != NULL, "malloc(32) returns non-NULL");
    if (p) {
        strcpy(p, "hello");
        ASSERT(strcmp(p, "hello") == 0, "written data reads back correctly");
        free(p);
    }
}

static void test_calloc_zero(void) {
    printf("\n--- test_calloc_zero ---\n");
    void *p = calloc(0, 10);
    ASSERT(p == NULL, "calloc(0, 10) returns NULL");
    p = calloc(10, 0);
    ASSERT(p == NULL, "calloc(10, 0) returns NULL");
}

static void test_calloc_zeroed(void) {
    printf("\n--- test_calloc_zeroed ---\n");
    char *p = (char *)calloc(1, 64);
    ASSERT(p != NULL, "calloc(1, 64) returns non-NULL");
    if (p) {
        int all_zero = 1;
        for (int i = 0; i < 64; i++)
            if (p[i] != 0) { all_zero = 0; break; }
        ASSERT(all_zero, "calloc memory is zeroed");
        free(p);
    }
}

static void test_free_reuse(void) {
    printf("\n--- test_free_reuse ---\n");
    void *a = malloc(100);
    ASSERT(a != NULL, "first malloc succeeds");
    free(a);
    void *b = malloc(100);
    ASSERT(b != NULL, "second malloc after free succeeds");
    ASSERT(a == b, "freed block is reused (same pointer)");
    free(b);
}

static void test_free_null(void) {
    printf("\n--- test_free_null ---\n");
    free(NULL);  /* should not crash */
    ASSERT(1, "free(NULL) does not crash");
}

static void test_malloc_stats(void) {
    printf("\n--- test_malloc_stats ---\n");
    void *p = malloc(50);
    malloc_stats();
    free(p);
    ASSERT(1, "malloc_stats runs without crash");
}

int main(void) {
    printf("Running allocator tests...\n");

    test_malloc_zero();
    test_malloc_basic();
    test_calloc_zero();
    test_calloc_zeroed();
    test_free_reuse();
    test_free_null();
    test_malloc_stats();

    printf("\n--- Summary ---\n");
    printf("%d/%d tests passed\n", tests_passed, tests_run);
    return tests_passed == tests_run ? 0 : 1;
}
