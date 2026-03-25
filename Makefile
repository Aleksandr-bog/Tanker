CC=gcc
CFLAGS=-O3

all:
	$(CC) main.c image.c preprocess.c detect.c -o tanker $(CFLAGS)

run:
	./tanker image.pgm

clean:
	rm tanker