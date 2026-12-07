CC = gcc
CFLAGS = -Wall -Wextra -std=c11
SRCS = main.c keyboard.c stats.c compareguess.c randword.c
OBJS = $(SRCS:.c=.o)
TARGET = wordle
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS) $(TARGET)