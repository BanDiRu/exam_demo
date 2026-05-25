CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -O2

TARGET = exam_demo
SRCS = src/main.c src/students.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
