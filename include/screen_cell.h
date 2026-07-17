#ifndef SCREEN_CELL_H
#define SCREEN_CELL_H

typedef struct screen_cell {
    char character;
    int rope_index; // Index in the rope structure corresponding to this cell

} screen_cell;

#endif
