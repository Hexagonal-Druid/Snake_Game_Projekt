CC = gcc
CFLAGS = -D_XOPEN_SOURCE=700 -O0 -ggdb -Wall -Wextra -std=c99
LIBS = -lncursesw
SRCDIR = src
SOURCES = $(SRCDIR)/main.c $(SRCDIR)/utils.c $(SRCDIR)/snake.c $(SRCDIR)/game.c $(SRCDIR)/render.c $(SRCDIR)/config.c $(SRCDIR)/ui.c
OBJS = $(SOURCES:.c=.o)
TARGET = snake_game

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(SRCDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

# Не удаляем settings.cfg и highscores.cfg при очистке, так как это файлы с настройками пользователя