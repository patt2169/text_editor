#include <string.h>

#include "editor.h"
#include "terminal.h"
#include "char_buffer.h"
#include "input.h"
#include "output.h"
#include "debug.h"

#define MAX_LEAF_SIZE 16
void init_text_struct(editor_struct *E, char *data) {
    int len = strlen(data) + 1; // +1 for \0
    int leaf_size = MAX_LEAF_SIZE;
    int num_leaves = (len + leaf_size - 1) / leaf_size;

    rope** leaves = (rope**)malloc(sizeof(rope*) * num_leaves);
    E->file_length = 0;

    for (int i = 0; i < num_leaves; i++) {
        leaves[i] = (rope*)malloc(sizeof(rope));
        if (!leaves[i]) {
            return;
        }

        if(i == num_leaves - 1) {
            leaf_size = len - i * MAX_LEAF_SIZE; // Adjust length for the last leaf
        } else {
            leaf_size = MAX_LEAF_SIZE;
        }

        leaves[i]->kind = ROPE_KIND_LEAF;
        leaves[i]->data.leaf.buf.data = malloc(E->screen_cols * sizeof(char));
        if (!leaves[i]->data.leaf.buf.data) {
            free(leaves[i]);
            return;
        }

        leaves[i]->data.leaf.buf.length = leaf_size;
        E->file_length += leaf_size;
        leaves[i]->data.leaf.buf.capacity = 4;

        memcpy(leaves[i]->data.leaf.buf.data, data + i * MAX_LEAF_SIZE, leaf_size);
    }

    E->root = rope_merge_leaves(leaves, 0, num_leaves);
    E->print_index = 0;
    debug_print_rope(E->root, 0);
}

int main() {
    init_logging();

    editor_struct *E = (editor_struct*)malloc(sizeof(editor_struct));
    enable_raw_mode();
    init_terminal_vars(E);
    init_text_struct(E, "This is a test string for the rope data structure. It will be split into multiple leaves based on the maximum leaf size defined in the code.\nnewline\nAnother line of text to test the rope structure.\nEnd of test string.");
    E->halted = 0;

    while(E->halted == 0) {
        editor_refresh_screen(E);
        editor_process_keypress(E);
    }
    debug_print("Editor halted, exiting...\n");
    debug_print("Final cursor position: (%d, %d), index: %d\n", E->cursor_x, E->cursor_y, E->cursor_index);
    die("Dying...");
    return 0;
}
