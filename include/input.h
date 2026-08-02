#ifndef INPUT_H
#define INPUT_H

#include <stdlib.h>
#include "editor.h"

void editor_process_keypress(editor_struct *E);
void process_arrow_keys(editor_struct *E, int c);
void process_input(editor_struct *E, int c);

int left_arrow_handler(editor_struct *E);
int decrement_cursor_x(editor_struct *E, int *x, int *y);

int right_arrow_handler(editor_struct *E);
int increment_cursor_x(editor_struct *E, int *x, int *y);

int up_arrow_handler(editor_struct *E);

int down_arrow_handler(editor_struct *E);
int scan_screen_backwards_for_nonempty(editor_struct *E, int *cur_X, int *cur_Y);

int move_curs_to_index(editor_struct *E, int needed_index);
int scan_forwards_to_index(editor_struct *E, int needed_index);
int scan_backwards_to_index(editor_struct *E, int needed_index);

#endif
