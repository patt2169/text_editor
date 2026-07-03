#include <stdlib.h>
#include "rope.h"
#include "editor.h"

static int rope_length(const rope *r) {
    if (!r) {
        return 0;
    }
    if (r->kind == ROPE_KIND_LEAF) {
        return r->data.leaf.buf.length;
    }
    return r->data.internal.left_weight + rope_length(r->data.internal.right);
}
static int rope_newlines(const rope *r) {
    if (!r) {
        return 0;
    }
    if (r->kind == ROPE_KIND_LEAF) {
        return r->data.leaf.buf.newlines;
    }
    return r->data.internal.left_newlines + rope_newlines(r->data.internal.right);
}

rope *rope_new_leaf(char_buffer buf) {
    rope *r = malloc(sizeof *r);
    if (!r) {
        return NULL;
    }
    r->kind = ROPE_KIND_LEAF;
    r->data.leaf.buf = buf;
    return r;
}
rope *rope_new_internal(rope *left, rope *right) {
    if (!left || !right) {
        return NULL;
    }
    rope *r = malloc(sizeof *r);
    if (!r) {
        return NULL;
    }
    r->kind = ROPE_KIND_INTERNAL;
    r->data.internal.left = left;
    r->data.internal.right = right;
    r->data.internal.left_weight = rope_length(left);
    r->data.internal.left_newlines = rope_newlines(left);
    return r;
}

void rope_free(rope *r) {
    if (!r) {
        return;
    }
    if (r->kind == ROPE_KIND_INTERNAL) {
        rope_free(r->data.internal.left);
        rope_free(r->data.internal.right);
    } else {
        freeBuf(&r->data.leaf.buf);
    }
    free(r);
}

rope **rope_collect_leaves(rope *node, rope **retval) {
    if (!node || !retval) {
        return retval;
    }

    if (node->kind == ROPE_KIND_LEAF) {
        *retval = node;
        return retval + 1;
    }

    retval = rope_collect_leaves(node->data.internal.left, retval);
    return rope_collect_leaves(node->data.internal.right, retval);
}

rope *rope_merge_leaves(rope **leaves, int start, int end) {
    if (!leaves || start >= end) {
        return NULL;
    }

    int range = end - start;
    if (range == 1) {
        return leaves[start];
    }

    int mid = start + (range / 2);
    rope *left = rope_merge_leaves(leaves, start, mid);
    rope *right = rope_merge_leaves(leaves, mid, end);

    if (!left || !right) {
        return left ? left : right;
    }

    return rope_new_internal(left, right);
}

int rope_get_string_segment(rope *node, char_buffer *retval, int index, int length) {
    if (!node || !retval || length <= 0) {
        return 0;
    }

    if (node->kind == ROPE_KIND_LEAF) {
        int available = node->data.leaf.buf.length - index;
        if (available <= 0) {
            return 0;
        }
        if (length > available) {
            length = available;
        }
        return appendCharBuf(retval, &node->data.leaf.buf.data[index], length);
    }

    int written = 0;
    int left_weight = node->data.internal.left_weight;

    if (index < left_weight) {
        int take = left_weight - index;
        if (take > length) {
            take = length;
        }
        written += rope_get_string_segment(node->data.internal.left, retval, index, take);
        length -= take;
    }

    if (length > 0) {
        int right_index = index >= left_weight ? index - left_weight : 0;
        written += rope_get_string_segment(node->data.internal.right, retval, right_index, length);
    }

    return written;
}

char_buffer *rope_make_printable_string(editor_struct *E, rope *node, char_buffer *retval, int *cur_index, int *cur_X, int *cur_Y) {
    if (!E || !node || !retval || !cur_index || !cur_X || !cur_Y) {
        return retval;
    }

    if (node->kind == ROPE_KIND_LEAF) {
        int pos = *cur_index;
        while (pos < node->data.leaf.buf.length && *cur_Y < E->screen_rows) {
            char ch = node->data.leaf.buf.data[pos];

            if (ch == '\n') {
                appendCharBuf(retval, "\x1b[K\r\n~", 6);
                (*cur_Y)++;
                *cur_X = 0;
            } else {
                appendCharBuf(retval, &ch, 1);
                (*cur_X)++;
                if (*cur_X >= E->screen_cols-1) {
                    appendCharBuf(retval, "\x1b[K\r\n~", 6);
                    (*cur_Y)++;
                    *cur_X = 0;
                }
            }

            pos++;
        }

        *cur_index = pos;
        return retval;
    }

    int left_weight = node->data.internal.left_weight;
    int left_index = *cur_index;
    if (left_index > left_weight) {
        left_index = left_weight;
    }

    rope_make_printable_string(E, node->data.internal.left, retval, &left_index, cur_X, cur_Y);
    if (*cur_Y >= E->screen_rows) {
        *cur_index = left_index;
        return retval;
    }

    int right_index = *cur_index >= left_weight ? *cur_index - left_weight : 0;
    rope_make_printable_string(E, node->data.internal.right, retval, &right_index, cur_X, cur_Y);
    *cur_index = *cur_index < left_weight ? left_index : left_weight + right_index;
    return retval;
}
