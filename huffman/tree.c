#include "tree.h"
#include "heap.h"
#include <stdlib.h>
#include <string.h>

HNode *hnode_leaf(uint8_t symbol, long freq) {
    HNode *n  = malloc(sizeof *n);
    n->symbol = symbol;
    n->freq   = freq;
    n->left   = n->right = NULL;
    return n;
}

HNode *hnode_internal(HNode *left, HNode *right) {
    HNode *n  = malloc(sizeof *n);
    n->symbol = 0;
    n->freq   = left->freq + right->freq;
    n->left   = left;
    n->right  = right;
    return n;
}

void hnode_free(HNode *root) {
    if (!root) return;
    hnode_free(root->left);
    hnode_free(root->right);
    free(root);
}

HNode *tree_build(long freq[ALPHABET]) {
    MinHeap *h = heap_create(ALPHABET);

    for (int i = 0; i < ALPHABET; i++)
        if (freq[i] > 0)
            heap_insert(h, hnode_leaf((uint8_t)i, freq[i]));

    /* Edge case: single distinct symbol. */
    if (h->size == 1) {
        HNode *only = heap_pop(h);
        HNode *root = hnode_internal(only, hnode_leaf(only->symbol, 0));
        heap_free(h);
        return root;
    }

    while (h->size > 1) {
        HNode *a = heap_pop(h);
        HNode *b = heap_pop(h);
        heap_insert(h, hnode_internal(a, b));
    }

    HNode *root = heap_pop(h);
    heap_free(h);
    return root;
}

/* Recursive DFS to build bit-string codes. */
static void dfs(HNode *node, char *path, int depth, char *codes[ALPHABET]) {
    if (!node->left && !node->right) {
        path[depth] = '\0';
        codes[node->symbol] = strdup(path);
        return;
    }
    if (node->left)  { path[depth] = '0'; dfs(node->left,  path, depth+1, codes); }
    if (node->right) { path[depth] = '1'; dfs(node->right, path, depth+1, codes); }
}

void tree_generate_codes(HNode *root, char *codes[ALPHABET]) {
    char path[ALPHABET];
    memset(codes, 0, ALPHABET * sizeof(char *));
    if (root) dfs(root, path, 0, codes);
}
