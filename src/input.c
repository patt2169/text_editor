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
        case ARROW_RIGHT: {
            process_arrow_keys(E, c);
            break;
        }
        case CTRL_KEY('r'): {
            E->root = rope_rebalance(E->root);
            break;
        }
        case CTRL_KEY('s'): {
            E->print_index = rope_next_newline(E, E->print_index);
            debug_print("print index is now %i\n", E->print_index);
            break;
        }
        case CTRL_KEY('w'): {
            E->print_index = rope_prev_newline(E, E->print_index);
            debug_print("print index is now %i\n", E->print_index);
            break;
        }
        case '\r':
            process_input(E, '\n');
            E->cursor_x = 1;
            E->cursor_y++;
            E->cursor_index++;
            break;
        case BACKSPACE:
            process_input(E, c);
            decrement_cursor(E);
            break;
        default:
            process_input(E, c);
            E->cursor_x++;
            E->cursor_index++;
            break;
    }
}

void process_input(editor_struct *E, int c) {
    int retval = rope_insert_char(E->root, c, E->cursor_index);
    if (retval != 0) {
        if (retval != -1 && retval != 1) {
            debug_print("Unexpected return value from rope_insert_char: %d\n", retval);
        }
        E->file_length += retval; // Adjust file length based on insertion or deletion
    }
    else {
        debug_print("Failed to insert char '%c' at index %d\n", c, E->cursor_index);
        //die("Failed to insert char");
    }
    
    if (DEBUG_LEVEL > 0) {
        debug_print("Inserting char '%c' at index %d\n", c, E->cursor_index);
        debug_print_rope(E->root, 0);
    }
}

void process_arrow_keys(editor_struct *E, int c) {
    switch (c) {
        case ARROW_LEFT: {
            decrement_cursor(E);
            break;
        }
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
            E->cursor_index = rope_next_newline(E, E->cursor_index); // start of line below
            int end_of_line = rope_next_newline(E, E->cursor_index) - 1;
            debug_print("end_of_line=%i, cursor_index=%i\n", end_of_line, E->cursor_index);
            if (E->cursor_x <= end_of_line - E->cursor_index) {
                E->cursor_index += E->cursor_x - 1;
            } else {
                E->cursor_x = end_of_line - E->cursor_index + 1;
                E->cursor_index = end_of_line;
            }
            E->cursor_y++;
            break;
        }
        case ARROW_RIGHT: {
            debug_print("ARROW_RIGHT: cursor_index=%i, file_length=%i\n", E->cursor_index, E->file_length);
            increment_cursor(E);
            break;
        }
    }
}

int decrement_cursor(editor_struct *E) {
    if (E->cursor_index > 0) {
        if (E->cursor_x > 1) {
            E->cursor_x--;
        } else {
            E->cursor_y--;
            E->cursor_x = E->screen_cols-2; // Move to the end of the previous line
        }
        // TODO: Skip '\n' when moving left, need to implement wrapping to last char of prev line
        E->cursor_index--;
        return 1;
    }
    return 0;
}
int increment_cursor(editor_struct *E) {
    if (E->cursor_index < E->file_length) {
        if (E->cursor_x < E->screen_cols-2) { // Need to implement checking for '\n'
            E->cursor_x++;
        } else {
            E->cursor_y++;
            E->cursor_x = 1; // Move to the start of the next line
        }
        E->cursor_index++;
        return 1;
    }
    return 0;
}