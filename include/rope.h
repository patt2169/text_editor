#ifndef ROPE_H
#define ROPE_H

#include "char_buffer.h"
#include "screen_cell.h"

#define LEAF_MAX_CAPACITY 32 // Maximum number of characters in a leaf node
#define LEAF_EXPANSION_FACTOR 2 // Factor by which to expand a leaf node's capacity when needed
#define ROPE_EMPTY_INDEX -1 // Special value indicating that a screen cell does not correspond to any character in the rope

typedef struct EDITOR_STRUCT editor_struct;

typedef enum rope_kind {
    ROPE_KIND_INTERNAL,
    ROPE_KIND_LEAF
} rope_kind;

typedef struct rope {
    rope_kind kind;
    union {
        struct {
            int left_weight;
            struct rope *left;
            struct rope *right;
        } internal;
        struct {
            char_buffer buf;
        } leaf;
    } data;
} rope;

int rope_length(const rope *r);

rope *rope_new_leaf(char_buffer buf);
rope *rope_new_internal(rope *left, rope *right);
void rope_free(rope *r);

int rope_update_screen_cells(editor_struct *E, rope *node, screen_cell **screen_cells, int cur_index, int *abs_index, int *cur_X, int *cur_Y);

rope *rope_rebalance(rope *root);

rope **rope_collect_leaves(rope *node, int *capacity);
rope *rope_merge_leaves(rope **leaves, int start, int end);

int rope_insert_char(rope *node, char c, int index);

#endif
