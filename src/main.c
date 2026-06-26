#include "editor.h"
#include "terminal.h"
#include "char_buffer.h"

#include <unistd.h>
#include <stdio.h>
#include <string.h>

/*** input ***/
void editorProcessKeypress() {
    char c = editorReadKey();
    switch (c) {
        case CTRL_KEY('q'):
            write(STDOUT_FILENO, "\x1b[2J", 4);
            write(STDOUT_FILENO, "\x1b[H", 3);

            exit(0);
        break;
    }
}

/*** output ***/
void editorDrawRows(editor_struct *E, char_buffer *buf) {
    for (int i = 0; i < E->screen_rows-1; i++) {
        if (i == E->screen_rows / 3) {
            makeLine(E, buf, "HELLO!!!");
        } else {
            appendCharBuf(buf, "~\x1b[K\r\n", 6);
        }
    }
    appendCharBuf(buf, "~\x1b[K", 4); // No \n to keep from scrolling down
}

void editorRefreshScreen(editor_struct *E) {
    char_buffer buf;
    buf.length = 0;
    buf.data = NULL;

    appendCharBuf(&buf, "\x1b[?25l", 6);
    appendCharBuf(&buf, "\x1b[H", 3);

    editorDrawRows(E, &buf);

    appendCharBuf(&buf, "\x1b[H", 3);
    appendCharBuf(&buf, "\x1b[?25h", 6);

    write(STDOUT_FILENO, buf.data, buf.length);
    freeBuf(&buf);
}

int makeLine(editor_struct *E, char_buffer *buf, char *s) {
    int s_len = strlen(s);
    if (s_len > E->screen_cols-1) s_len = E->screen_cols-1; // -1 for ~

    appendCharBuf(buf, "~", 1);
    appendCharBuf(buf, s, s_len);
    appendCharBuf(buf, "\x1b[K\r\n", 5);
    return s_len;
}


int main() {
    editor_struct *E = (editor_struct*)malloc(sizeof(editor_struct));
    enableRawMode();
    initEditor(E);

    while(1) {
        editorRefreshScreen(E);
        editorProcessKeypress();
    }
    return 0;
}