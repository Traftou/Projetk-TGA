CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -O2
SANFLAGS = -g -fsanitize=address,undefined

SRCS = main.c TGA.c OperaDIONS.c
OBJS = $(SRCS:.c=.o)
TARGET = photoshop

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c TGA.h OperaDIONS.h
	$(CC) $(CFLAGS) -c $< -o $@

asan:
	$(CC) -std=c11 -Wall -Wextra -Werror $(SANFLAGS) $(SRCS) -o $(TARGET)_asan

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET)_asan