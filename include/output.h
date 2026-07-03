#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdlib.h>
#include "editor.h"
#include "char_buffer.h"

void editorDrawRows(editor_struct *E, char_buffer *buf);
void editorRefreshScreen(editor_struct *E);
int makeLine(editor_struct *E, char_buffer *buf, char *s);

#endif
