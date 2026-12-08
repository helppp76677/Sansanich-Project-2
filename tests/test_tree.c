#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "../src/avlset.c"

static int check(const Node *node, int64_t low, int64_t high) {
    if (node == NULL) {
        return 0;
    }
    assert(low < node->key && node->key < high);
    int left = check(node->left, low, node->key);
    int right = check(node->right, node->key, high);
    assert(left - right >= -1 && left - right <= 1);
    int height = 1 + (left > right ? left : right);
    assert(node->height == height);
    uint32_t size = 1;
    if (node->left != NULL) {
        size += node->left->size;
    }
    if (node->right != NULL) {
        size += node->right->size;
    }
    assert(node->size == size);
    return height;
}

int main(void) {
    int orders[4][3] = {{1, 2, 3}, {3, 2, 1}, {3, 1, 2}, {1, 3, 2}};
    AvlSet *set = avlset_create();
    assert(set != NULL);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            avlset_insert(set, orders[i][j]);
            check(set->root, INT64_MIN, INT64_MAX);
        }
        assert(set->root->key == 2);
        avlset_clear(set);
    }
    for (int key = 0; key < 100; key++) {
        avlset_insert(set, key);
        check(set->root, INT64_MIN, INT64_MAX);
    }
    for (int count = 100; count > 0; count--) {
        assert(set->root != NULL && set->root->size == (uint32_t)count);
        avlset_delete(set, set->root->key);
        check(set->root, INT64_MIN, INT64_MAX);
    }
    assert(set->root == NULL);
    avlset_destroy(set);
    puts("OK");
    return 0;
}
