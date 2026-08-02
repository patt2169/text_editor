#include <stdlib.h>
#include <string.h>

#include "rope.h"
#include "editor.h"
#include "debug.h"
#include "terminal.h"
#include "screen_cell.h"

int rope_length(const rope *r) {
    if (!r) {
        return 0;
    }
    if (r->kind == ROPE_KIND_LEAF) {
        return r->data.leaf.buf.length;
    }
    return r->data.internal.left_weight + rope_length(r->data.internal.right);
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

    rope *r = (rope*)malloc(sizeof(rope));
    if (!r) {
        return NULL;
    }

    r->kind = ROPE_KIND_INTERNAL;
    r->data.internal.left = left;
    r->data.internal.right = right;
    r->data.internal.left_weight = rope_length(left);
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
        free_buf(&r->data.leaf.buf);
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
        die("Invalid slice length in rope_copy_slice");
        return out;
    }

    out.data = malloc(buf->capacity * sizeof(char));
    if (!out.data) {
        die("Failed to allocate memory for char_buffer slice");
        return out;
    }

    memcpy(out.data, buf->data + start, len);
    out.length = len;
    int new_cap = 2;
    while (new_cap < len) {
        new_cap *= 2;
    }
    out.capacity = new_cap; // Set the capacity to the next power of 2

    return out;
}

// Insert char at index, returns 1 on success, 0 on failure, -1 on backspace
int rope_insert_char(rope *node, char c, int index) {
    if (!node || index < 0) {
        debug_print("Invalid parameters to rope_insert_char: node=%p, index=%d\n", (void*)node, index);
        die("Invalid parameters to rope_insert_char");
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
        return 1;
    }

    char_buffer *buf = &node->data.leaf.buf;
    int len = buf->length;

    if (c == BACKSPACE) {
        memmove(buf->data + index, buf->data + index + 1, len - index);
        buf->length = len - 1;
        return -1;
    }

    if (LEAF_MAX_CAPACITY >= len + 1) {
        char_buf_insert(buf, index, &c, 1); // Update the buffer with the new character
        return 1;
    }

    int split = len / 2;
    char_buffer left_buf = rope_copy_slice(buf, 0, split);
    char_buffer right_buf = rope_copy_slice(buf, split, len);
    
    free(node->data.leaf.buf.data);
    node->kind = ROPE_KIND_INTERNAL;
    node->data.internal.left = rope_new_leaf(left_buf);
    node->data.internal.right = rope_new_leaf(right_buf);
    if (index < split) {
        if (!rope_insert_char(node->data.internal.left, c, index)) {
            return 0;
        }
    } else {
        if (!rope_insert_char(node->data.internal.right, c, index - split)) {
            return 0;
        }
    }

    node->data.internal.left_weight = rope_length(node->data.internal.left);
    return 1;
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
    if (!root) {
        return NULL;
    }

    int num_leaves = 0;
    
    rope **leaves = rope_collect_leaves(root, &num_leaves);
    
    if (!leaves) {
        return NULL;
    }

    debug_print("COLLECTED ALL LEAVES, num_leaves=%i\n", num_leaves);
    
    rope *new_root = rope_merge_leaves(leaves, 0, num_leaves);

    free(leaves);

    return new_root;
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
int rope_update_screen_cells(editor_struct *E, rope *node, screen_cell **screen_cells, int cur_index, int *abs_index, int *cur_X, int *cur_Y) {
    if (node->kind == ROPE_KIND_LEAF) {
        while (cur_index < node->data.leaf.buf.length && *cur_Y < E->screen_rows) {
            char ch = node->data.leaf.buf.data[cur_index];
            screen_cells[*cur_Y][*cur_X].character = ch;
            screen_cells[*cur_Y][*cur_X].rope_index = *abs_index;
            (*abs_index)++;

            if (ch == '\n') {
                for (int i = *cur_X+1; i < E->screen_cols-1; i++) {
                    screen_cells[*cur_Y][i].character = '\n';
                    screen_cells[*cur_Y][i].rope_index = ROPE_EMPTY_INDEX;
                }
                (*cur_Y)++;
                *cur_X = 0; // save cur_X to know line length
            } else {
                (*cur_X)++;
                if (*cur_X >= E->screen_cols-2) { // -2 to account for ~ and 1 to stop bleeding
                    screen_cells[*cur_Y][*cur_X+1].character = '\n'; // ensure each line ends with newline
                    screen_cells[*cur_Y][*cur_X+1].rope_index = SCREEN_CELL_END_OF_LINE_INDEX;

                    (*cur_Y)++;
                    *cur_X = 0; // save cur_X to know line length
                }
            }
            cur_index++;
        }
        if (*abs_index >= E->file_length) {
            while (*cur_Y < E->screen_rows) {
                for (int i = *cur_X; i < E->screen_cols-1; i++) {
                    screen_cells[*cur_Y][i].character = '\n';
                    screen_cells[*cur_Y][i].rope_index = ROPE_EMPTY_INDEX;
                }
                (*cur_Y)++;
                *cur_X = 0;
            }
        }
        return 1;
    }

    int left_weight = node->data.internal.left_weight;
    if (cur_index <= left_weight) {
        rope_update_screen_cells(E, node->data.internal.left, screen_cells, cur_index, abs_index, cur_X, cur_Y);
        if (*cur_Y >= E->screen_rows) {
            return 1;
        }
        cur_index = 0; // can print more so print first char in right child
    }
    else {
        cur_index -= left_weight; // starting point is somewhere in right tree
    }

    rope_update_screen_cells(E, node->data.internal.right, screen_cells, cur_index, abs_index, cur_X, cur_Y);
    return 1;
}

