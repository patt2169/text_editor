#include "editor.h"
#include "terminal.h"
#include "char_buffer.h"

#include <unistd.h>
#include <stdio.h>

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
    int y;
    for (y = 0; y < E->screen_rows-1; y++) {
        appendCharBuf(buf, "~\r\n");
    }
    appendCharBuf(buf, "~"); // No \n to keep from scrolling down
}

void editorRefreshScreen(editor_struct *E) {
    char_buffer buf;
    buf.length = 0;
    buf.data = NULL;

    appendCharBuf(&buf, "\x1b[?25l");
    appendCharBuf(&buf, "\x1b[2J");
    appendCharBuf(&buf, "\x1b[H");

    editorDrawRows(E, &buf);

    appendCharBuf(&buf, "\x1b[H");
    appendCharBuf(&buf, "\x1b[?25h");

    write(STDOUT_FILENO, buf.data, buf.length);
    freeBuf(&buf);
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