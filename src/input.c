#include "editor.h"
#include "input.h"
#include "terminal.h"
#include "rope.h"

#include "debug.h"

#include <unistd.h>

/*** input ***/
void editorProcessKeypress(editor_struct *E) {
    int c = editorReadKey();
    switch (c) {
        case CTRL_KEY('q'):
            write(STDOUT_FILENO, "\x1b[2J", 4);
            write(STDOUT_FILENO, "\x1b[H", 3);

            exit(0);
            break;
        case ARROW_LEFT:
        case ARROW_UP:
        case ARROW_DOWN:
        case ARROW_RIGHT:
            processArrowKeys(E, c);
            break;
        case CTRL_KEY('r'):
            E->root = rope_rebalance(E->root);
            break;
        case CTRL_KEY('s'):
            E->print_index = rope_next_newline(E);
            debug_print("print index is now %i\n", E->print_index);
            break;
        case '\r':
            processInput(E, '\n');
            E->cursur_x = 1;
            E->cursur_y++;
            break;
        case BACKSPACE:
            // TODO
            break;
        default:
            processInput(E, c);
            break;
    }
}

void processInput(editor_struct *E, int c) {
    //TODO implement inputting chars
    debug_print_rope(E->root, 0);
    rope_insert_char_line(E->root, c, E->cursur_y, E->cursur_x - 1);
    E->cursur_x++;
}

void processArrowKeys(editor_struct *E, int c) {
    switch (c) {
        case ARROW_LEFT:
            if (E->cursur_x - 1 >= 1) {
                E->cursur_x--;
            }
            break;
        case ARROW_UP:
            if (E->cursur_y - 1 >= 0) {
                E->cursur_y--;
            }
            break;
        case ARROW_DOWN:
            E->cursur_y++;
            break;
        case ARROW_RIGHT:
            E->cursur_x++;
            break;
    }
}
