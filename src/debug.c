#include <stdarg.h>
#include <stdio.h>

#include "debug.h"
#include "screen_cell.h"

FILE *debug_log = NULL;

void init_logging(void) {
    debug_log = fopen("editor_debug.log", "w");
}

void debug_print(const char *fmt, ...) {
    if (!debug_log) {
        return;
    }

    va_list ap;
    va_start(ap, fmt);
    vfprintf(debug_log, fmt, ap);
    va_end(ap);
    fflush(debug_log);
}

void debug_print_rope(const rope *node, int depth) {
    if (!node) {
        debug_print("%*snull\n", depth * 2, "");
        return;
    }

    if (node->kind == ROPE_KIND_LEAF) {
        debug_print("%*sleaf len=%d capacity=%d\n",
            depth * 2, "",
            node->data.leaf.buf.length,
            node->data.leaf.buf.capacity);
            if (DEBUG_LEVEL > 1) {
                debug_print_buffer_data(node, depth);
            }
        return;
    }

    debug_print("%*sinternal weight=%d\n",
        depth * 2, "",
        node->data.internal.left_weight);
    debug_print_rope(node->data.internal.left, depth + 1);
    debug_print_rope(node->data.internal.right, depth + 1);
}
// Print the actual data in the leaf buffer as hexadecimal values for better visibility of non-printable characters
void debug_print_buffer_data(const rope *leaf, int depth) {
    debug_print("%*sdata: ", depth * 2, "");
    for (int i = 0; i < leaf->data.leaf.buf.length; i++) {
        debug_print("%02x ", (unsigned char)leaf->data.leaf.buf.data[i]);
    }
    debug_print("\n");
}

void debug_print_screen_cells(screen_cell **cells, int rows, int cols) {
    if (!cells) {
        debug_print("Screen cells are NULL\n");
        return;
    }

    for (int y = 0; y < rows; y++) {
        debug_print("Row %d: ", y);
        for (int x = 0; x < cols; x++) {
            screen_cell cell = cells[y][x];
            if (cell.rope_index != ROPE_EMPTY_INDEX) {
                if(cell.character == '\n') {
                    debug_print("('\\n', %d) ", cell.rope_index);
                } else {
                    debug_print("('%c', %d) ", cell.character, cell.rope_index);
                }
            }
        }
        debug_print("\n");
    }
}
// tail -f editor_debug.log
// gdb ./editor core.