CC = gcc

CFLAGS = -Wall -Wextra -I../include

TARGET = mypreprocessor

SRCS = main.c comment_removal.c file_inclusion.c macro_substitution.c

OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)