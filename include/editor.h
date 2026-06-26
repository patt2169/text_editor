#ifndef EDITOR_H
#define EDITOR_H

#define CTRL_KEY(c) ((c) & 0x1f) // Defines all ctrl+(char) ASCII values

typedef struct EDITOR_STRUCT {
    int screen_cols, screen_rows;
}editor_struct;

#endif