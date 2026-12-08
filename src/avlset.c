#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    int height;
    uint32_t size;
    struct Node *left;
    struct Node *right;
} Node;

struct AvlSet {
    Node *root;
};

static int node_height(const Node *node) {
    if (node == NULL) {
        return 0;
    }
    return node->height;
}

static uint32_t node_size(const Node *node) {
    if (node == NULL) {
        return 0;
    }
    return node->size;
}

static void update_height_and_size(Node *node) {
    int left_height = node_height(node->left);
    int right_height = node_height(node->right);
    if (left_height > right_height) {
        node->height = left_height + 1;
    } else {
        node->height = right_height + 1;
    }
    node->size = 1 + node_size(node->left) + node_size(node->right);
}

static int balance_factor(const Node *node) {
    return node_height(node->left) - node_height(node->right);
}

static Node *rotate_right(Node *old_root) {
    Node *new_root = old_root->left;
    Node *middle_subtree = new_root->right;

    old_root->left = middle_subtree;
    new_root->right = old_root;

    update_height_and_size(old_root);
    update_height_and_size(new_root);
    return new_root;
}

static Node *rotate_left(Node *old_root) {
    Node *new_root = old_root->right;
    Node *middle_subtree = new_root->left;

    old_root->right = middle_subtree;
    new_root->left = old_root;

    update_height_and_size(old_root);
    update_height_and_size(new_root);
    return new_root;
}

static Node *rebalance(Node *root) {
    update_height_and_size(root);
    int balance = balance_factor(root);

    if (balance > 1) {
        if (balance_factor(root->left) < 0) {
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }
    if (balance < -1) {
        if (balance_factor(root->right) > 0) {
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }
    return root;
}

static Node *create_node(int32_t key) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }

    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    node->size = 1;
    return node;
}

static Node *insert_node(Node *root, int32_t key) {
    if (root == NULL) {
        return create_node(key);
    }

    if (key < root->key) {
        root->left = insert_node(root->left, key);
    } else if (key > root->key) {
        root->right = insert_node(root->right, key);
    } else {
        return root;
    }
    return rebalance(root);
}

static Node *delete_node(Node *root, int32_t key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->key) {
        root->left = delete_node(root->left, key);
    } else if (key > root->key) {
        root->right = delete_node(root->right, key);
    } else if (root->left == NULL) {
        Node *child = root->right;
        free(root);
        return child;
    } else if (root->right == NULL) {
        Node *child = root->left;
        free(root);
        return child;
    } else {
        Node *successor = root->right;
        while (successor->left != NULL) {
            successor = successor->left;
        }
        root->key = successor->key;
        root->right = delete_node(root->right, root->key);
    }
    return rebalance(root);
}

static void free_nodes(Node *node) {
    if (node == NULL) {
        return;
    }
    free_nodes(node->left);
    free_nodes(node->right);
    free(node);
}

AvlSet *avlset_create(void) {
    AvlSet *set = malloc(sizeof(AvlSet));
    if (set == NULL) {
        return NULL;
    }
    set->root = NULL;
    return set;
}

void avlset_clear(AvlSet *set) {
    if (set != NULL) {
        free_nodes(set->root);
        set->root = NULL;
    }
}

void avlset_destroy(AvlSet *set) {
    if (set == NULL) {
        return;
    }
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (set != NULL) {
        set->root = insert_node(set->root, key);
    }
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (set != NULL) {
        set->root = delete_node(set->root, key);
    }
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (set == NULL) {
        return false;
    }
    const Node *node = set->root;
    while (node != NULL) {
        if (key == node->key) {
            return true;
        }
        if (key < node->key) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL || result == NULL) {
        return false;
    }

    const Node *node = set->root;
    bool found = false;
    while (node != NULL) {
        if (node->key > key) {
            *result = node->key;
            found = true;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return found;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL || result == NULL) {
        return false;
    }

    const Node *node = set->root;
    bool found = false;
    while (node != NULL) {
        if (node->key < key) {
            *result = node->key;
            found = true;
            node = node->right;
        } else {
            node = node->left;
        }
    }
    return found;
}

static bool find_kth(const Node *node, uint32_t k, int32_t *result) {
    if (node == NULL) {
        return false;
    }

    uint32_t left_size = node_size(node->left);
    if (k < left_size) {
        return find_kth(node->left, k, result);
    }
    if (k == left_size) {
        *result = node->key;
        return true;
    }
    uint32_t index_in_right_subtree = k - left_size - 1;
    return find_kth(node->right, index_in_right_subtree, result);
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    if (set == NULL || result == NULL) {
        return false;
    }
    return find_kth(set->root, k, result);
}

static uint32_t count_less(const Node *node, int32_t key) {
    if (node == NULL) {
        return 0;
    }
    if (key < node->key) {
        return count_less(node->left, key);
    }

    uint32_t left_size = node_size(node->left);
    if (key == node->key) {
        return left_size;
    }
    return left_size + 1 + count_less(node->right, key);
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    if (set == NULL) {
        return 0;
    }
    return count_less(set->root, key);
}

static uint32_t count_greater(const Node *node, int32_t key) {
    if (node == NULL) {
        return 0;
    }
    if (key > node->key) {
        return count_greater(node->right, key);
    }

    uint32_t right_size = node_size(node->right);
    if (key == node->key) {
        return right_size;
    }
    return right_size + 1 + count_greater(node->left, key);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    if (set == NULL || left > right) {
        return 0;
    }
    uint32_t below = count_less(set->root, left);
    uint32_t above = count_greater(set->root, right);
    return node_size(set->root) - below - above;
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
}
