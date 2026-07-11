#ifndef CHAR_BUFFER_H
#define CHAR_BUFFER_H

typedef struct CHAR_BUFFER {
    char* data;
    int length;
    int newlines;
    int capacity;
}char_buffer;

int append_char_buf(char_buffer *buf_struct, char *s, int len);
int insert_char_buf(char_buffer *buf_struct, int index, char *s, int len);

void free_buf(char_buffer *buf_struct);

#endif
