#ifndef DEBUG_H
#define DEBUG_H

#include "rope.h"

#define DEBUG_LEVEL 1 // 0 = no debug, 1 = basic debug, 2 = verbose debug

void init_logging(void);
void debug_print(const char *fmt, ...);
void debug_print_rope(const rope *root, int depth);
void debug_print_buffer_data(const rope *leaf, int depth);
void debug_print_screen_cells(screen_cell **cells, int rows, int cols);

#endif