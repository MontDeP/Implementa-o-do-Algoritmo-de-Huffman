#ifndef TREE_H
#define TREE_H

#include <stdint.h>
#include <stddef.h>

#define ALPHABET 256

typedef struct HNode {
    uint8_t      symbol;
    long         freq;
    struct HNode *left, *right;
} HNode;

/* Allocate a leaf or internal node. */
HNode *hnode_leaf(uint8_t symbol, long freq);
HNode *hnode_internal(HNode *left, HNode *right);
void   hnode_free(HNode *root);

/* Build the tree from a frequency table (256 entries). */
HNode *tree_build(long freq[ALPHABET]);

/* Generate codes: codes[sym] is a heap-allocated bit-string ("0110..."). */
void tree_generate_codes(HNode *root, char *codes[ALPHABET]);

#endif
