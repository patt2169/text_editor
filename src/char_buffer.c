#include "char_buffer.h"

#include <stdlib.h>
#include <string.h>

int appendCharBuf(char_buffer *buf_struct, char *s) {
    int length = sizeof(s);
    char *retval = realloc(buf_struct->data, buf_struct->length + length);

    if (retval == NULL) {
        return -1;
    }
    memcpy(&retval[buf_struct->length], s, length);
    buf_struct->length += length;
    buf_struct->data = retval;
    return 0;
}

void freeBuf(char_buffer *buf_struct) {
    free (buf_struct->data);
}