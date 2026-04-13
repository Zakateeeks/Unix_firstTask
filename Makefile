CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11

all: myprogram

myprogram: main.c
	$(CC) $(CFLAGS) -o myprogram main.c

clean:
	rm -f myprogram A B C D A.gz B.gz