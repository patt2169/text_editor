#ifndef INPUT_H
#define INPUT_H

#include <stdlib.h>
#include "editor.h"

void editorProcessKeypress(editor_struct *E);
void processArrowKeys(editor_struct *E, int c);
void processInput(editor_struct *E, int c);

#endif
