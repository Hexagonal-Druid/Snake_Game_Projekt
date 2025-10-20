CC = gcc
CFLAGS = -D_XOPEN_SOURCE=700 -O3 -Wall -Wextra -std=c99
LIBS = -lncursesw
SRCDIR = src
SOURCES = $(SRCDIR)/main.c $(SRCDIR)/utils.c $(SRCDIR)/snake.c $(SRCDIR)/game.c $(SRCDIR)/render.c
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