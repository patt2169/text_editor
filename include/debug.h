#ifndef DEBUG_H
#define DEBUG_H

#include "rope.h"

void init_logging(void);
void debug_print(const char *fmt, ...);
void debug_print_rope(const rope *root, int depth);

#endif