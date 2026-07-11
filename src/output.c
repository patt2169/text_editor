#include "editor.h"
#include "output.h"
#include "char_buffer.h"

#include <stdio.h>
#include <unistd.h>
#include <string.h>

#include <assert.h>

/*** output ***/
void editor_draw_rows(editor_struct *E, char_buffer *buf)
{
    int cur_index = E->print_index;
    int cur_x = 0;
    int cur_y = 0;

    append_char_buf(buf, "~", 1);
    rope_make_printable_string(E, E->root, buf, cur_index, &cur_x, &cur_y);

    for (int i = cur_y; i < E->screen_rows - 1; i++)
    {
        append_char_buf(buf, "\x1b[K\r\n~", 6);
    }

    append_char_buf(buf, "\x1b[K", 3); // No \n to keep from scrolling down
}

void editor_refresh_screen(editor_struct *E)
{
    char_buffer buf;
    buf.length = 0;
    buf.data = NULL;
    buf.capacity = 0;

    append_char_buf(&buf, "\x1b[?25l", 6); // make cursor invisible (to stop flickering during drawing)
    append_char_buf(&buf, "\x1b[H", 3);    // move cursor to top left

    editor_draw_rows(E, &buf);

    char str[32];
    snprintf(str, sizeof(str), "\x1b[%d;%dH", E->cursor_y + 1, E->cursor_x + 1); // +1 to convert to 1-indexed
    append_char_buf(&buf, str, strlen(str));                                     // move cursor

    append_char_buf(&buf, "\x1b[?25h", 6); // make cursor visible again

    write(STDOUT_FILENO, buf.data, buf.length);
    free_buf(&buf);
}

int make_line(editor_struct *E, char_buffer *buf, char *s)
{
    int s_len = strlen(s);
    if (s_len > E->screen_cols - 2)
        s_len = E->screen_cols - 2; // -1 for ~ and 1 to stop bleeding

    append_char_buf(buf, "~", 1);
    append_char_buf(buf, s, s_len);
    append_char_buf(buf, "\x1b[K\r\n", 5);
    return s_len;
}
