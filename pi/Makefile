CC = gcc
CFLAGS = -O2 -Wall -Wextra
LDLIBS = -lasound -lm

all: play_wav

play_wav: play_wav.c wav.c wav.h
	$(CC) $(CFLAGS) -o play_wav play_wav.c wav.c $(LDLIBS)

clean:
	rm -f play_wav

.PHONY: all clean
