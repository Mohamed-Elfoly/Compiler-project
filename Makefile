CC = gcc
CFLAGS = -Wall -g

SRCS = src/main.c src/scan.c src/util.c
OBJS = $(SRCS:.c=.o)
EXEC = cminus

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(EXEC)

test: $(EXEC)
	./$(EXEC) test/test1.cm
	./$(EXEC) test/test2.cm

.PHONY: all clean test