#include "char_buffer.h"
#include "rope.h"
#include "terminal.h"
#include "debug.h"

#include <stdlib.h>
#include <string.h>

#include <assert.h>

int char_buf_append(char_buffer *buf_struct, char *s, int len) {
    int new_length = buf_struct->length + len;
    char *retval = buf_struct->data;
    if (new_length >= buf_struct->capacity) {
        retval = realloc(buf_struct->data, new_length);
        if (retval == NULL) {
            return -1;
        }
        buf_struct->capacity = new_length;
    }

    memcpy(&retval[buf_struct->length], s, len);
    buf_struct->length = new_length;
    buf_struct->data = retval;
    return new_length;
}

int char_buf_insert(char_buffer *buf_struct, int index, char *s, int len) {
    int new_length = buf_struct->length + len;
    assert(index >= 0 && index <= buf_struct->length);

    if (new_length > buf_struct->capacity) {
        while (new_length > buf_struct->capacity) {
            buf_struct->capacity *= LEAF_EXPANSION_FACTOR; // FROM ROPE.H
        }

        char *new_data = realloc(buf_struct->data, buf_struct->capacity);

        if (!new_data) {
            die("Memory allocation failed in char_buf_insert");
            return -1; // Allocation failed
        }
        buf_struct->data = new_data;
    }

    memmove(&buf_struct->data[index + len], &buf_struct->data[index], buf_struct->length - index);
    memcpy(&buf_struct->data[index], s, len);

    buf_struct->length = new_length;
    return new_length;
}

void free_buf(char_buffer *buf_struct) {
    free (buf_struct->data);
}