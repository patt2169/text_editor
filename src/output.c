#include "editor.h"
#include "output.h"
#include "char_buffer.h"
#include "debug.h"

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

    rope_update_screen_cells(E, E->root, E->screen_cells, cur_index, &cur_index, &cur_x, &cur_y);
    for (int i = 0; i < E->screen_rows-1; i++)
    {
        char_buf_append(buf, "~", 1);
        for (int j = 0; j < E->screen_cols-1; j++)
        {
            char ch = E->screen_cells[i][j].character;
            int index = E->screen_cells[i][j].rope_index;
            if (ch == '\n') {
                break;
            }
            else if (ch == '\0') {
                char_buf_append(buf, " ", 1);
            }
            else {
                char_buf_append(buf, &ch, 1);
            }
        }
        char_buf_append(buf, "\x1b[K\r\n", 5);
    }
}

void editor_refresh_screen(editor_struct *E)
{
    char_buffer buf;
    buf.length = 0;
    buf.data = NULL;
    buf.capacity = 0;

    char_buf_append(&buf, "\x1b[?25l", 6); // make cursor invisible (to stop flickering during drawing)
    char_buf_append(&buf, "\x1b[H", 3);    // move cursor to top left

    editor_draw_rows(E, &buf);

    char str[32];
    if (E->screen_cells[E->cursor_y][E->cursor_x].rope_index != E->cursor_index && E->screen_cells[E->cursor_y+1][0].rope_index != E->cursor_index) {
        debug_print("----------- WARNING -----------\n");
        debug_print("Cursor index in screen_cells (%d) at (%d, %d) does not match rope cursor index (%d) \n", E->screen_cells[E->cursor_y][E->cursor_x].rope_index, E->cursor_x, E->cursor_y, E->cursor_index);
    }
    snprintf(str, sizeof(str), "\x1b[%d;%dH", E->cursor_y + 1, E->cursor_x + 1 + 1); // +1 to convert to 1-indexed, +1 to x to skip ~
    char_buf_append(&buf, str, strlen(str));                                     // move cursor

    char_buf_append(&buf, "\x1b[?25h", 6); // make cursor visible again

    write(STDOUT_FILENO, buf.data, buf.length);
    free_buf(&buf);
}

int make_line(editor_struct *E, char_buffer *buf, char *s)
{
    int s_len = strlen(s);
    if (s_len > E->screen_cols - 2)
        s_len = E->screen_cols - 2; // -1 for ~ and 1 to stop bleeding

    char_buf_append(buf, "~", 1);
    char_buf_append(buf, s, s_len);
    char_buf_append(buf, "\x1b[K\r\n", 5);
    return s_len;
}
