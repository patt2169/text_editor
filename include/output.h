#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdlib.h>
#include "editor.h"
#include "char_buffer.h"

void editor_draw_rows(editor_struct *E, char_buffer *buf);
void editor_refresh_screen(editor_struct *E);
int make_line(editor_struct *E, char_buffer *buf, char *s);

#endif
