#include "midi_in.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int midi_find_port(const char *match, char *out, size_t out_size){
	int card = -1;

	/* Walk through every sound card on the system */
	while (snd_card_next(&card) == 0 && card >= 0){
		char ctl_name[32];
		snprintf(ctl_name, sizeof(ctl_name), "hw:%d", card);

		snd_ctl_t *ctl;
		if (snd_ctl_open(&ctl, ctl_name, 0) < 0){ continue; }

		/* Does the current sound card have a MIDI port? */
		int device = -1;
		int has_midi = (snd_ctl_rawmidi_next_device(ctl, &device) == 0 && device >= 0);
		snd_ctl_close(ctl);
		if (!has_midi){ continue; }

		/* Does its name contain what we're looking for? */
		char *name = NULL;
		char *longname = NULL;
		snd_card_get_name(card, &name);
		snd_card_get_longname(card, &longname);
		int found = (name && strstr(name, match)) || (longname && strstr(longname, match));
		free(name);
		free(longname);

		if (found){
			snprintf(out, out_size, "hw:%d,%d,0", card, device);
			return 0;
		}
	}
	return -1;
}


snd_rawmidi_t *midi_open(const char *port){
	snd_rawmidi_t *in = NULL;
	int err = snd_rawmidi_open(&in, NULL, port, SND_RAWMIDI_NONBLOCK);

	if (err < 0){
		fprintf(stderr, "Can't open MIDI port '%s': %s\n", port, snd_strerror(err));
		return NULL;
	}
	return in;
}


void midi_close(snd_rawmidi_t *in){
	if (in){ snd_rawmidi_close(in); }
}


void midi_parser_init(MidiParser *p){
	p->status = 0;
	p->count = 0;
}


/* How many data bytes follow a status byte (for the messages we care about). */
static int data_bytes_for(uint8_t status){
	switch (status & 0xF0){
		case 0xC0:		// Program change
		case 0xD0: return 1;	// Channel pressure
		default:   return 2;    // note on/off, control change, etc.
	}
}


bool midi_parse_byte(MidiParser *p, uint8_t byte, MidiMessage *msg){
	if (byte >= 0xF8){ return false; } 		// IGNORE: real-time bytes (clock)

	if (byte >= 0x80){				// Status byte starts a new message
		p->status = (byte < 0xF0) ? byte : 0; 	// IGNORE: system messages (temporary)
		p->count = 0;
		return false;
	}

	if (p->status == 0){ return false; } 		// IGNORE: date byte with no status

	p->data[p->count++] = byte;
	if (p->count < data_bytes_for(p->status)){ return false; }

	msg->status = p->status;
	msg->data1  = p->data[0];
	msg->data2  = (p->count > 1) ? p->data[1] : 0;
	p->count = 0; 					// Status is kept: MIDI "running status" has possibility of reusing later
	return true;
}
