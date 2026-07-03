#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdlib.h>
#include "editor.h"

void die(const char *s);

void disableRawMode();
void enableRawMode();
void initTerminalVars(editor_struct *E);
int getWindowSize(int *rows, int *cols);

int editorReadKey();

#endif
