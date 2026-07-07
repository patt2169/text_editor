#include <stdarg.h>
#include <stdio.h>

#include "debug.h"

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

void debug_print_rope(const rope *root, int depth) {
    if (!root) {
        debug_print("%*snull\n", depth * 2, "");
        return;
    }

    if (root->kind == ROPE_KIND_LEAF) {
        debug_print("%*sleaf len=%d newlines=%d capacity=%d\n",
            depth * 2, "",
            root->data.leaf.buf.length,
            root->data.leaf.buf.newlines,
            root->data.leaf.buf.capacity);
        return;
    }

    debug_print("%*sinternal weight=%d newlines=%d\n",
        depth * 2, "",
        root->data.internal.left_weight,
        root->data.internal.left_newlines);
    debug_print_rope(root->data.internal.left, depth + 1);
    debug_print_rope(root->data.internal.right, depth + 1);
}
// tail -f editor_debug.log
// debug_print("Cursor moved to x:%d y:%d\n", cursor_x, cursor_y);