#include "editor.h"
#include "input.h"
#include "terminal.h"

#include <unistd.h>

/*** input ***/
void editorProcessKeypress(editor_struct *E) {
    int c = editorReadKey();
    switch (c) {
        case CTRL_KEY('q'):
            write(STDOUT_FILENO, "\x1b[2J", 4);
            write(STDOUT_FILENO, "\x1b[H", 3);

            exit(0);
            break;
        case ARROW_LEFT:
        case ARROW_UP:
        case ARROW_DOWN:
        case ARROW_RIGHT:
            processArrowKeys(E, c);
            break;
        default:
            processInput(E, c);
            break;
    }
}

void processInput(editor_struct *E, int c) {
    //TODO implement inputting chars
}

void processArrowKeys(editor_struct *E, int c) {
    switch (c) {
        case ARROW_LEFT:
            if (E->pos_x - 1 >= 0) {
                E->pos_x--;
            }
            break;
        case ARROW_UP:
            if (E->pos_y - 1 >= 0) {
                E->pos_y--;
            }
            break;
        case ARROW_DOWN:
            E->pos_y++;
            break;
        case ARROW_RIGHT:
            E->pos_x++;
            break;
    }
}
