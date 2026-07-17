#ifndef CHAR_BUFFER_H
#define CHAR_BUFFER_H

typedef struct CHAR_BUFFER {
    char* data;
    int length;
    int capacity;
}char_buffer;

int char_buf_append(char_buffer *buf_struct, char *s, int len);
int char_buf_insert(char_buffer *buf_struct, int index, char *s, int len);

void free_buf(char_buffer *buf_struct);

#endif
