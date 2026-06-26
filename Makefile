editor: src/main.c src/terminal.c src/char_buffer.c
	$(CC) src/main.c src/terminal.c src/char_buffer.c -o editor -Iinclude -Wall -Wextra -pedantic -std=c11