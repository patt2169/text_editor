#ifndef EDITOR_H
#define EDITOR_H

#include "rope.h"

#define CTRL_KEY(c) ((c) & 0x1f) // Defines all ctrl+(char) ASCII values

enum EDITOR_KEYS {
    BACKSPACE = 127,
    ARROW_LEFT = 1000,
    ARROW_RIGHT,
    ARROW_UP,
    ARROW_DOWN
};

typedef struct EDITOR_STRUCT {
    int screen_cols, screen_rows;   // dimensions of the terminal window
    int cursor_x, cursor_y;         // coordinates of cursor on screen, 1-indexed
    int print_index, cursor_index;  // print_index keeps track of first printed char, cursor_index keeps track of the index of the char at cursor
    rope *root;                     // holds the text
}editor_struct;

#endif