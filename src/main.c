#include "editor.h"
#include "terminal.h"
#include "char_buffer.h"
#include "input.h"
#include "output.h"

void initTextStruct(editor_struct *E, char *data, int len) {
    rope** leaves = (rope**)malloc(sizeof(rope*) * 3);

    leaves[0] = (rope*)malloc(sizeof(rope));
    leaves[0]->kind = ROPE_KIND_LEAF;
    leaves[0]->data.leaf.buf.data = data;
    leaves[0]->data.leaf.buf.length = len;
    leaves[0]->data.leaf.buf.capacity = len;

    leaves[1] = (rope*)malloc(sizeof(rope));
    leaves[1]->kind = ROPE_KIND_LEAF;
    leaves[1]->data.leaf.buf.data = data;
    leaves[1]->data.leaf.buf.length = len;
    leaves[1]->data.leaf.buf.capacity = len;

    leaves[2] = (rope*)malloc(sizeof(rope));
    leaves[2]->kind = ROPE_KIND_LEAF;
    leaves[2]->data.leaf.buf.data = data;
    leaves[2]->data.leaf.buf.length = len;
    leaves[2]->data.leaf.buf.capacity = len;

    E->root = rope_merge_leaves(leaves, 0, 3);
}

int main() {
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
