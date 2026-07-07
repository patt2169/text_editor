#ifndef ROPE_H
#define ROPE_H

#include "char_buffer.h"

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
            int left_newlines;
            struct rope *left;
            struct rope *right;
        } internal;
        struct {
            char_buffer buf;
        } leaf;
    } data;
} rope;

rope *rope_new_leaf(char_buffer buf);
rope *rope_new_internal(rope *left, rope *right);
void rope_free(rope *r);
// recursively saves string starting at index of length into retval, returns current saved length
int rope_get_string_segment(rope *node, char_buffer *retval, int index, int length);
char_buffer *rope_make_printable_string(editor_struct *E, rope *node, char_buffer *retval, int cur_index, int *cur_X, int *cur_Y);

int rope_next_newline(editor_struct *E);


rope *rope_rebalance(rope *root);

rope **rope_collect_leaves(rope *node, int *capacity);
rope *rope_merge_leaves(rope **leaves, int start, int end);

int rope_insert_char(rope *node, char c, int index);
int rope_insert_char_line(rope *node, char c, int line, int col);

#endif
