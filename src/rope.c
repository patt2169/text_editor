#include <stdlib.h>
#include <string.h>
#include "rope.h"
#include "editor.h"
#include "debug.h"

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
    debug_print("ALLOCATING NEW INTERNAL\n");
    rope *r = (rope*)malloc(sizeof(rope));
    debug_print("FINISHED ALLOC\n");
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

char_buffer rope_copy_slice(const char_buffer *buf, int start, int end) {
    char_buffer out = {0};
    if (!buf || start < 0 || end < start || end > buf->length) {
        return out;
    }

    int len = end - start;
    if (len <= 0) {
        return out;
    }

    out.data = malloc(buf->capacity * sizeof(char));
    if (!out.data) {
        return out;
    }

    memcpy(out.data, buf->data + start, len);
    out.length = len;
    out.capacity = buf->capacity; // Keep the same capacity as the original buffer
    out.newlines = 0;

    for (int i = 0; i < len; i++) {
        if (out.data[i] == '\n') {
            out.newlines++;
        }
    }

    return out;
}

int rope_insert_char_line(rope *node, char c, int line, int col) {
    if (!node || line < 0 || col < 0) {
        return -1;
    }

    if (node->kind == ROPE_KIND_LEAF) {
        int current_line = 0;
        for (int index = 0; index < node->data.leaf.buf.length; index++) {
            if (current_line == line) {
                debug_print("calling insert_char in line, index=%i, col=%i\n", index, col);
                return rope_insert_char(node, c, index + col);
            }

            if (node->data.leaf.buf.data[index] == '\n') {
                current_line++;
            }
        }

        return node->data.leaf.buf.length;
    }

    int left_newlines = node->data.internal.left_newlines;
    if (line < left_newlines) {
        return rope_insert_char_line(node->data.internal.left, c, line, col);
    }
    else if (line == left_newlines) {
        if (node->data.internal.left->kind == ROPE_KIND_LEAF) {
        }
    }
    return rope_insert_char_line(node->data.internal.right, c, line - left_newlines, col);
}

// Insert char at index
int rope_insert_char(rope *node, char c, int index) {
    if (!node || index < 0) {
        return 0;
    }

    if (node->kind == ROPE_KIND_INTERNAL) {
        int left_weight = node->data.internal.left_weight;
        if (index < left_weight) {
            if (!rope_insert_char(node->data.internal.left, c, index)) {
                return 0;
            }
        } else {
            if (!rope_insert_char(node->data.internal.right, c, index - left_weight)) {
                return 0;
            }
        }

        node->data.internal.left_weight = rope_length(node->data.internal.left);
        node->data.internal.left_newlines = rope_newlines(node->data.internal.left);
        return 1;
    }

    char_buffer *buf = &node->data.leaf.buf;
    int len = buf->length;

    if (buf->capacity >= len + 1) {
        memmove(buf->data + 1 + index, buf->data + index, len-index);
        buf->data[index] = c;

        buf->length = len + 1;
        if (c == '\n') {
            buf->newlines++;
        }
        return 1;
    }

    int split = len / 2;
    char_buffer left_buf = rope_copy_slice(buf, 0, split);
    char_buffer right_buf = rope_copy_slice(buf, split, len);
    
    free(node->data.leaf.buf.data);
    node->kind = ROPE_KIND_INTERNAL;
    node->data.internal.left = rope_new_leaf(left_buf);
    node->data.internal.right = rope_new_leaf(right_buf);

    if (!rope_insert_char(node->data.internal.left, c, index)) {
        return 0;
    }

    node->data.internal.left_weight = rope_length(node->data.internal.left);
    node->data.internal.left_newlines = rope_newlines(node->data.internal.left);
    return 1;
}
static int rope_scan_from_index(rope *node, int abs_index, int local_index,
                                int *num_chars_checked, int limit) {
    if (!node || !num_chars_checked || limit < 0) {
        return -1;
    }

    if (node->kind == ROPE_KIND_LEAF) {
        char_buffer *buf = &node->data.leaf.buf;
        if (local_index < 0 || local_index >= buf->length) {
            return -1;
        }

        for (int i = local_index; i < buf->length; i++) {
            (*num_chars_checked)++;
            if (*num_chars_checked > limit) {
                return -2;
            }

            if (buf->data[i] == '\n') {
                return abs_index + i;
            }
        }

        return -1;
    }

    int left_weight = node->data.internal.left_weight;
    if (local_index < left_weight) {
        int found = rope_scan_from_index(node->data.internal.left, abs_index, local_index,
                                         num_chars_checked, limit);
        if (found != -1) {
            return found;
        }

        return rope_scan_from_index(node->data.internal.right, abs_index + left_weight, 0,
                                    num_chars_checked, limit);
    }

    return rope_scan_from_index(node->data.internal.right, abs_index + left_weight,
                                local_index - left_weight, num_chars_checked, limit);
}

// Returns index of next newline character or print_index - screen_cols
int rope_next_newline(editor_struct *E) {
    debug_print("next_newline called, print_index = %i\n", E->print_index);
    if (!E) {
        return -1;
    }

    int num_chars_checked = 0;
    if (E->print_index < 0) {
        return -1;
    }

    int result = rope_scan_from_index(E->root, 0, E->print_index, &num_chars_checked, E->screen_cols);
    if (result >= 0) {
        return result + 1; // +1 to skip the newline char itself
    }

    return E->print_index + E->screen_cols;
}

static int rope_count_leaves(const rope *node) {
    if (!node) {
        return 0;
    }

    if (node->kind == ROPE_KIND_LEAF) {
        return 1;
    }

    return rope_count_leaves(node->data.internal.left) +
           rope_count_leaves(node->data.internal.right);
}

static void rope_collect_leaves_recursive(rope *node, rope **leaves, int *index) {
    if (!node || !leaves || !index) {
        return;
    }

    if (node->kind == ROPE_KIND_LEAF) {
        leaves[(*index)++] = node;
        return;
    }

    rope_collect_leaves_recursive(node->data.internal.left, leaves, index);
    rope_collect_leaves_recursive(node->data.internal.right, leaves, index);
}

// Rebalances rope
rope *rope_rebalance(rope *root) {
    int starting_capacity = 0;
    rope **leaves = (rope**)malloc(sizeof(rope*) * starting_capacity);
    if (!leaves) {
        return NULL;
    }

    leaves = rope_collect_leaves(root, &starting_capacity);
    if (!leaves) {
        free(leaves);
        return NULL;
    }

    debug_print("COLLECTED ALL LEAVES, cap=%i, num_leaves=%i\n", starting_capacity, starting_capacity);
    return rope_merge_leaves(leaves, 0, starting_capacity);
}

// Takes rope and returns a dynamically sized array of leaf pointers
rope **rope_collect_leaves(rope *node, int *capacity) {
    if (!node || !capacity) {
        return NULL;
    }

    int leaf_count = rope_count_leaves(node);
    rope **retval = (rope**)malloc(sizeof(rope*) * leaf_count);
    if (!retval) {
        return NULL;
    }

    *capacity = leaf_count;

    int index = 0;
    rope_collect_leaves_recursive(node, retval, &index);
    return retval;
}
// Takes leaves and returns root of rope made from those leaves
rope *rope_merge_leaves(rope **leaves, int start, int end) {
    if (!leaves || start > end) {
        debug_print("UNEXPECTEDLY RETURNING NULL in rope_merge_leaves\n");
        return NULL;
    }

    int range = end - start;
    if (range == 1) {
        debug_print("returning leaf[%i]\n", start);
        return leaves[start];
    }

    int mid = start + (range / 2);
    debug_print("calling merges, start=%i, mid=%i, end=%i\n", start, mid, end);
    rope *left = rope_merge_leaves(leaves, start, mid);
    rope *right = rope_merge_leaves(leaves, mid, end);
    debug_print("finished %i to %i\n", start, end);

    if (left == NULL || right == NULL) {
        return left ? left : right;
    }

    return rope_new_internal(left, right);
}
// Builds printable string from rope
char_buffer *rope_make_printable_string(editor_struct *E, rope *node, char_buffer *retval, int cur_index, int *cur_X, int *cur_Y) {
    if (!E || !node || !retval || !cur_X || !cur_Y) {
        return retval;
    }

    if (node->kind == ROPE_KIND_LEAF) {
        while (cur_index < node->data.leaf.buf.length && *cur_Y < E->screen_rows) {
            char ch = node->data.leaf.buf.data[cur_index];

            if (ch == '\n') {
                appendCharBuf(retval, "\x1b[K\r\n~", 6);
                (*cur_Y)++;
                *cur_X = 0; // save cur_X to know line length
            } else {
                appendCharBuf(retval, &ch, 1);
                (*cur_X)++;
                if (*cur_X >= E->screen_cols-1) {
                    appendCharBuf(retval, "\x1b[K\r\n~", 6);
                    (*cur_Y)++;
                    *cur_X = 0; // save cur_X to know line length
                }
            }

            cur_index++;
        }

        return retval;
    }

    int left_weight = node->data.internal.left_weight;
    if (cur_index <= left_weight) {
        rope_make_printable_string(E, node->data.internal.left, retval, cur_index, cur_X, cur_Y);
        if (*cur_Y >= E->screen_rows) {
            return retval;
        }
        cur_index = 0; // can print more so print first char in right child
    }
    else {
        cur_index -= left_weight; // starting point is somewhere in right tree
    }

    rope_make_printable_string(E, node->data.internal.right, retval, cur_index, cur_X, cur_Y);
    return retval;
}
