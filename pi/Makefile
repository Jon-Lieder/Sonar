CC = gcc
CFLAGS = -O2 -Wall -Wextra
LDLIBS = -lasound -lm

all: play_wav sonar

play_wav: play_wav.c wav.c wav.h
	$(CC) $(CFLAGS) -o play_wav play_wav.c wav.c $(LDLIBS)

sonar: sonar.c midi_in.c midi_in.h mixer.c mixer.h audio_out.c audio_out.h wav.c wav.h
	$(CC) $(CFLAGS) -o sonar sonar.c midi_in.c mixer.c audio_out.c wav.c $(LDLIBS)

clean:
	rm -f play_wav sonar

.PHONY: all clean
