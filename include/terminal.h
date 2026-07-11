#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdlib.h>
#include "editor.h"

void die(const char *s);

void disable_raw_mode();
void enable_raw_mode();
void init_terminal_vars(editor_struct *E);
int get_window_size(int *rows, int *cols);

int editor_read_key();

#endif
