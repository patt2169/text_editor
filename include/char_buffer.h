#ifndef CHAR_BUFFER_H
#define CHAR_BUFFER_H

typedef struct CHAR_BUFFER {
    char* data;
    int length;
    int newlines;
    int capacity;
}char_buffer;

int appendCharBuf(char_buffer *buf_struct, char *s, int len);
int insertCharBuf(char_buffer *buf_struct, int index, char *s, int len);

void freeBuf(char_buffer *buf_struct);

#endif
