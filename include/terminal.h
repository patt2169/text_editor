#include <stdlib.h>

void die(const char *s);

void disableRawMode();
void enableRawMode();
void initEditor(editor_struct *E);
int getWindowSize(int *rows, int *cols);

char editorReadKey();
