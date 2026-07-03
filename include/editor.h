#ifndef EDITOR_H
#define EDITOR_H

#include "rope.h"

#define CTRL_KEY(c) ((c) & 0x1f) // Defines all ctrl+(char) ASCII values

enum EDITOR_KEYS {
    ARROW_LEFT = 1000,
    ARROW_RIGHT,
    ARROW_UP,
    ARROW_DOWN
};

typedef struct EDITOR_STRUCT {
    int screen_cols, screen_rows;
    int pos_x, pos_y;
    rope *root;
}editor_struct;

#endif