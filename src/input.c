#include "editor.h"
#include "input.h"
#include "terminal.h"
#include "rope.h"

#include "debug.h"

#include <unistd.h>

/*** input ***/
void editor_process_keypress(editor_struct *E) {
    int c = editor_read_key();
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
            process_arrow_keys(E, c);
            break;
        case CTRL_KEY('r'):
            E->root = rope_rebalance(E->root);
            break;
        case CTRL_KEY('s'):
            E->print_index = rope_next_newline(E, E->print_index);
            debug_print("print index is now %i\n", E->print_index);
            break;
        case '\r':
            process_input(E, '\n');
            E->cursor_x = 1;
            E->cursor_y++;
            break;
        case BACKSPACE:
            // TODO
            break;
        default:
            process_input(E, c);
            break;
    }
}

void process_input(editor_struct *E, int c) {
    //TODO implement inputting chars
    debug_print_rope(E->root, 0);
    rope_insert_char(E->root, c, E->cursor_index);
    E->cursor_x++;
    E->cursor_index++;
}

void process_arrow_keys(editor_struct *E, int c) {
    switch (c) {
        case ARROW_LEFT:
            if (E->cursor_x - 1 >= 1) {
                E->cursor_x--;
                E->cursor_index--;
            }
            break;
        case ARROW_UP: {
            int end_of_line = rope_prev_newline(E, E->cursor_index) - 1;
            E->cursor_index = rope_prev_newline(E, end_of_line);

            if (E->cursor_x <= end_of_line - E->cursor_index) {
                E->cursor_index += E->cursor_x - 1;
            } else {
                E->cursor_x = end_of_line - E->cursor_index + 1;
                E->cursor_index = end_of_line;
            }
            E->cursor_y--;
            break;
        }
        case ARROW_DOWN: {
            E->cursor_index = rope_next_newline(E, E->cursor_index);
            int end_of_line = rope_next_newline(E, E->cursor_index) - 1;

            if (E->cursor_x <= end_of_line - E->cursor_index) {
                E->cursor_index += E->cursor_x - 1;
            } else {
                E->cursor_x = end_of_line - E->cursor_index + 1;
                E->cursor_index = end_of_line;
            }
            E->cursor_y++;
            break;
        }
        case ARROW_RIGHT:
            if (E->cursor_x + 1 <= E->screen_cols) {
                E->cursor_x++;
                E->cursor_index++;
            }
            break;
    }
}
