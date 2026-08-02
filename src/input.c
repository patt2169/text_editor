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
        case CTRL_KEY('d'): {
            debug_print_screen_cells(E->screen_cells, E->screen_rows, E->screen_cols);
            break;
        }
        case CTRL_KEY('f'): {
            debug_print("Cursor position: (%d, %d), cursor_index: %d, print_index: %d, file_length: %d\n", E->cursor_x, E->cursor_y, E->cursor_index, E->print_index, E->file_length);
            debug_print("Screen dimensions: %d cols x %d rows\n", E->screen_cols, E->screen_rows);
            debug_print("Rope structure:\n");
            debug_print_rope(E->root, 0);
            break;
        }
        case CTRL_KEY('s'): {
            //E->print_index = rope_next_newline(E, E->print_index);
            break;
        }
        case CTRL_KEY('w'): {
            //E->print_index = rope_prev_newline(E, E->print_index);
            break;
        }
        case '\r':
            process_input(E, '\n');
            E->cursor_x = 0;
            E->cursor_y++;
            E->cursor_index++;
            break;
        case BACKSPACE:
            if (E->cursor_index > 0) {
                process_input(E, c);
                left_arrow_handler(E);
            }
            break;
        default:
            process_input(E, c);
            right_arrow_handler(E);
            break;
    }
}

void process_input(editor_struct *E, int c) {
    int index = E->cursor_index;
    if (c == BACKSPACE) {
        index--;
    }
    int retval = rope_insert_char(E->root, c, index);
    if (retval != 0) {
        if (retval != -1 && retval != 1) {
            debug_print("Unexpected return value from rope_insert_char: %d\n", retval);
            die("Unexpected return value from rope_insert_char");
        }
        //update screen_cells after insertion to reflect new character
        int cur_index = E->print_index;
        int cur_x = 0;
        int cur_y = 0;
        rope_update_screen_cells(E, E->root, E->screen_cells, cur_index, &cur_index, &cur_x, &cur_y);
        E->file_length += retval; // Adjust file length based on insertion or deletion
    }
    else {
        debug_print("Failed to insert char '%c' at index %d\n", c, index);
        die("Failed to insert char");
    }
}

void process_arrow_keys(editor_struct *E, int c) {
    switch (c) {
        case ARROW_LEFT: {
            left_arrow_handler(E);
            break;
        }
        case ARROW_UP: {
            up_arrow_handler(E);
            break;
        }
        case ARROW_DOWN: {
            down_arrow_handler(E);
            break;
        }
        case ARROW_RIGHT: {
            right_arrow_handler(E);
            break;
        }
    }
}

int up_arrow_handler(editor_struct *E) {
    if (E->cursor_y > 0) {
        E->cursor_y--;
        if (scan_screen_backwards_for_nonempty(E, &E->cursor_x, &E->cursor_y) == 1) {
            E->cursor_index = E->screen_cells[E->cursor_y][E->cursor_x].rope_index;
            return 1;
        }
        else {
            E->cursor_y++; // Move back down since no non-empty cell
            debug_print("No non-empty cell found when moving cursor up from index %d\n", E->cursor_index);
            return 0;
        }
    }
    else {
        debug_print("Cursor is at the top row, cannot move up\n");
        return 0;
    }
}

int down_arrow_handler(editor_struct *E) {
    E->cursor_y++;
    if (scan_screen_backwards_for_nonempty(E, &E->cursor_x, &E->cursor_y) == 1) {
        E->cursor_index = E->screen_cells[E->cursor_y][E->cursor_x].rope_index;
        return 1;
    }
    else {
        E->cursor_y--; // Move back up since no non-empty cell
        // scan_screen_forwards_for_nonempty(E, &E->cursor_x, &E->cursor_y); // TODO
        debug_print("No non-empty cell found when moving cursor down from index %d\n", E->cursor_index);
        return 0;
    }
}

int scan_screen_backwards_for_nonempty(editor_struct *E, int *ret_X, int *ret_Y) {
    int local_Y = *ret_Y;
    for(int i = *ret_X; i >= 0; i--) {
        if(E->screen_cells[local_Y][i].rope_index != ROPE_EMPTY_INDEX) {
            *ret_Y = local_Y;
            *ret_X = i;
            return 1;
        }
    }
    return 0;
}

int left_arrow_handler(editor_struct *E) {
    if (move_curs_to_index(E, E->cursor_index - 1)) {
        return 1;
    }
    debug_print("No non-empty cell found when moving cursor left from index %d\n", E->cursor_index);
    return 0;
}

int decrement_cursor_x(editor_struct *E, int *x, int *y) {
    if (*x > 0) {
        (*x)--;
        return 1;
    }
    else {
        if (*y > 0) {
            (*y)--;
            *x = E->screen_cols; // Move to the end of the previous line
            if (scan_screen_backwards_for_nonempty(E, x, y)) {
                return 1;
            }
        }
        else {
            //TODO: Handle scrolling up
            debug_print("Cursor is at the top-left corner, cannot decrement further\n");
            return 0;
        }
    }
    debug_print("No non-empty cell found when decrementing cursor from (%d, %d)\n", *x, *y);
    return 0;
}

int right_arrow_handler(editor_struct *E) {
    if (move_curs_to_index(E, E->cursor_index + 1)) {
        return 1;
    }
    debug_print("No non-empty cell found when moving cursor right from index %d\n", E->cursor_index);
    return 0;
}

int move_curs_to_index(editor_struct *E, int needed_index) {
    if (needed_index > E->file_length || needed_index < 0) {
        debug_print("move_curs_to_index called with impossible needed_index(%i)\n", needed_index);
        return 0;
    }

    screen_cell cur_cell = E->screen_cells[E->cursor_y][E->cursor_x];
    if (needed_index >= cur_cell.rope_index) {
        if (scan_forwards_to_index(E, needed_index)) {
            return 1;
        }
        debug_print("move_curs_to_index failed, needed_index(%i)\n", needed_index);
        return 0;
    }
    else {
        if (scan_backwards_to_index(E, needed_index)) {
            return 1;
        }
        debug_print("move_curs_to_index failed, needed_index(%i)\n", needed_index);
        return 0;
    }
}

int scan_forwards_to_index(editor_struct *E, int needed_index) {
    int cur_x = E->cursor_x;
    int cur_y = E->cursor_y;
    screen_cell cur_cell = E->screen_cells[cur_y][cur_x];
    while (cur_y < E->screen_rows) {
        while (cur_cell.rope_index != ROPE_EMPTY_INDEX ) {
            if (cur_cell.rope_index == needed_index) {
                E->cursor_x = cur_x;
                E->cursor_y = cur_y;
                E->cursor_index = needed_index;

                return 1;
            }
            cur_x++;
            cur_cell = E->screen_cells[cur_y][cur_x];
        }
        cur_x = 0;
        cur_y++;
        cur_cell = E->screen_cells[cur_y][cur_x];
    }
    debug_print("scan_forwards_to_index couldnt find needed_index(%i)\n", needed_index);
    return 0;
}

int scan_backwards_to_index(editor_struct *E, int needed_index) {
    int cur_x = E->cursor_x;
    int cur_y = E->cursor_y;
    screen_cell cur_cell = E->screen_cells[cur_y][cur_x];
    while (cur_y >= 0) {
        while (cur_x >= 0) {
            if (cur_cell.rope_index == needed_index) {
                E->cursor_x = cur_x;
                E->cursor_y = cur_y;
                E->cursor_index = needed_index;

                return 1;
            }
            cur_x--;
            cur_cell = E->screen_cells[cur_y][cur_x];
        }
        cur_x = E->screen_cols - 2;
        cur_y--;
    }
    debug_print("scan_backwards_to_index couldnt find needed_index(%i)\n", needed_index);
    return 0;
}

int increment_cursor_x(editor_struct *E, int *x, int *y) {
    if (E->screen_cells[*y][*x].rope_index != ROPE_EMPTY_INDEX) {
        (*x)++; // Move right
        return 1;
    }

    (*y)++; // Move to the start of the next line
    *x = 0;

    if (E->screen_cells[*y][*x].rope_index != ROPE_EMPTY_INDEX) {
        return 1;
    }

    debug_print("No non-empty cell found when incrementing cursor from (%d, %d)\n", *x, *y);
    return 0;
}