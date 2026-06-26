
typedef struct CHAR_BUFFER {
    char* data;
    int length;
}char_buffer;

int appendCharBuf(char_buffer *buf_struct, char *s, int len);

void freeBuf(char_buffer *buf_struct);
