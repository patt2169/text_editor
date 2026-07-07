#include <string.h>

#include "editor.h"
#include "terminal.h"
#include "char_buffer.h"
#include "input.h"
#include "output.h"
#include "debug.h"

void initTextStruct(editor_struct *E, char *data, int len) {
    rope** leaves = (rope**)malloc(sizeof(rope*) * 3);

    for (int i = 0; i < 3; i++) {
        leaves[i] = (rope*)malloc(sizeof(rope));
        if (!leaves[i]) {
            return;
        }

        leaves[i]->kind = ROPE_KIND_LEAF;
        leaves[i]->data.leaf.buf.data = malloc(E->screen_cols * sizeof(char));
        if (!leaves[i]->data.leaf.buf.data) {
            free(leaves[i]);
            return;
        }

        leaves[i]->data.leaf.buf.length = len;
        leaves[i]->data.leaf.buf.capacity = E->screen_cols;
        leaves[i]->data.leaf.buf.newlines = 0;

        memcpy(leaves[i]->data.leaf.buf.data, data, len);
        for (int j = 0; j < len; j++) {
            if (leaves[i]->data.leaf.buf.data[j] == '\n') {
                leaves[i]->data.leaf.buf.newlines++;
            }
        }
    }

    E->root = rope_merge_leaves(leaves, 0, 3);
    E->print_index = 0;
    debug_print_rope(E->root, 0);
}

int main() {
    init_logging();

    editor_struct *E = (editor_struct*)malloc(sizeof(editor_struct));
    enableRawMode();
    initTerminalVars(E);
    initTextStruct(E, "TESTING1 ----- newline\nTESTING2 ----- this is a word, newline\n", sizeof("TESTING1 ----- newline\nTESTING2 ----- this is a word, newline\n"));

    while(1) {
        editorRefreshScreen(E);
        editorProcessKeypress(E);
    }
    return 0;
}
