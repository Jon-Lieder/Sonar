#ifndef MIDI_IN_H
#define MIDI_IN_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <alsa/asoundlib.h>


/* A complete MIDI message */
typedef struct{
	uint8_t status;		// Note on/off
	uint8_t data1;		// note
	uint8_t data2;		// velocity
} MidiMessage;


/* Turns a stream of raw MIDI bytes into a complete message */
typedef struct{
	uint8_t status;		// current status bye
	uint8_t data[2];
	int count;		// amount of bytes collected so far
} MidiParser;


int midi_find_port(const char *match, char *out, size_t out_size);
snd_rawmidi_t *midi_open(const char *port);
void midi_close(snd_rawmidi_t *in);
void midi_parser_init(MidiParser *p);
bool midi_parse_byte(MidiParser *p, uint8_t byte, MidiMessage *msg);


#endif
