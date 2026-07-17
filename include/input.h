#ifndef INPUT_H
#define INPUT_H

#include <stdlib.h>
#include "editor.h"

void editor_process_keypress(editor_struct *E);
void process_arrow_keys(editor_struct *E, int c);
void process_input(editor_struct *E, int c);

int decrement_cursor(editor_struct *E);
int increment_cursor(editor_struct *E);

#endif
