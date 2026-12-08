#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {
        int x;
        if (scanf("%d", &x) != 1) {
            break;
        }

        if (strcmp(cmd, "INSERT") == 0) {
            avlset_insert(set, x);
        } else if (strcmp(cmd, "DELETE") == 0) {
            avlset_delete(set, x);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            if (avlset_exists(set, x)) {
                puts("true");
            } else {
                puts("false");
            }
        } else if (strcmp(cmd, "NEXT") == 0) {
            int32_t result;
            if (avlset_next(set, x, &result)) {
                printf("%d\n", (int)result);
            } else {
                puts("none");
            }
        } else if (strcmp(cmd, "PREV") == 0) {
            int32_t result;
            if (avlset_prev(set, x, &result)) {
                printf("%d\n", (int)result);
            } else {
                puts("none");
            }
        } else if (strcmp(cmd, "KTH") == 0) {
            int32_t result;
            if (avlset_kth(set, x, &result)) {
                printf("%d\n", (int)result);
            } else {
                puts("none");
            }
        } else if (strcmp(cmd, "RANK") == 0) {
            unsigned int count = avlset_rank(set, x);
            printf("%u\n", count);
        } else if (strcmp(cmd, "RANGE_COUNT") == 0) {
            int right;
            if (scanf("%d", &right) != 1) {
                break;
            }
            unsigned int count = avlset_range_count(set, x, right);
            printf("%u\n", count);
        } else {
            status = EXIT_FAILURE;
            break;
        }
    }
    avlset_destroy(set);
    return status;
}
