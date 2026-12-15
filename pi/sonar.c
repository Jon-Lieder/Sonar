#include <errno.h>
#include <signal.h>
#include <stdio.h>

#include "audio_out.h"
#include "midi_in.h"
#include "mixer.h"
#include "wav.h"

#define BLOCK_FRAMES 128
#define LATENCY_US   10000	// 10ms buffer
#define FIRST_NOTE   36		// Pad 1 = 36 ... Pad 8 = 43. 36: Kick standard
#define MIDI_NOTE_ON 0x90


/* Sound for each pad, in pad order */
#define SAMPLE_NAMES { "kick", "snare", "closedHH", "openHH", "crash", "ride", "sample", "bass" }

/* Load all samples (If sample missing, corresponding works but no sound) */
static void load_samples(Sample samples[], const char *folder){
	const char *names[NUM_VOICES] = SAMPLE_NAMES;
	for (int i = 0; i < NUM_VOICES; i++){
		char path[512];
		snprintf(path, sizeof(path), "%s/%s.wav", folder, names[i]);

		if (wav_load(path, &samples[i]) != 0){
			fprintf(stderr, "Pad %d: couldn't load %s (silent)\n", i + 1, path);
			samples[i].samples = NULL;
			samples[i].num_frames = 0;
		}
		else{
			printf("Pad %d: %s\n", i+1, names[i]);
		}
	}
}


/* Read every MIDI bye waiting right now and trigger sounds */
static void handle_midi(snd_rawmidi_t *in, MidiParser *parser, Mixer *mixer, Sample samples[]){
	uint8_t buf[64];
	ssize_t n;

	while ((n = snd_rawmidi_read(in, buf, sizeof(buf))) > 0){
		for (ssize_t i = 0; i < n ; i++){
			MidiMessage msg;
			if (!midi_parse_byte(parser, buf[i], &msg)){ continue; }

			/* Note ON with velocity > 0 (Note OFF: Velocity = 0 */
			if ((msg.status & 0xF0) == MIDI_NOTE_ON && msg.data2 > 0){
				int pad = msg.data1 - FIRST_NOTE;
				if (pad >= 0 && pad < NUM_VOICES){
					mixer_trigger(mixer, pad, &samples[pad]);
				}
			}
		}
	}
}


int main(int argc, char **argv){
	const char *folder = (argc >= 2) ? argv[1] : "../Samples";
	const char *device = (argc >= 3) ? argv[2] : "default";

	/* Samples */
	Sample samples[NUM_VOICES];
	load_samples(samples, folder);

	/* MIDI: use given port or look for the PICO by name */
	char port[32];
	if (argc >= 4){
		snprintf(port, sizeof(port), "%s", argv[3]);
	}
	else if (midi_find_port("Sonar", port, sizeof(port)) != 0 &&
		 midi_find_port("4021" , port, sizeof(port)) != 0){
		fprintf(stderr, "Couldn't find the Pico. Check 'amidi -l', then pass the port, e.g. ./sonar ../Samples %s hw:3,0,0\n", device);
		return 1;
	}
	snd_rawmidi_t *midi = midi_open(port);
	if (!midi) return 1;
	printf("MIDI: %s\n", port);

	/* Audio */
	snd_pcm_t *pcm = audio_open(device, LATENCY_US);

	if (!pcm){ midi_close(midi); return 1; }

	Mixer mixer;
	mixer_init(&mixer);
	MidiParser parser;
	midi_parser_init(&parser);

	/* Main loop: 
		- Read pads
		- Mix a block
		- Send to the sound card
		- audio_write() waits for room on card (paces the loop) */
	int16_t block[BLOCK_FRAMES];
	while (1) {
		handle_midi(midi, &parser, &mixer, samples);
		mixer_render(&mixer, block, BLOCK_FRAMES);

		if (audio_write(pcm, block, BLOCK_FRAMES) != 0 ){ break;  }
	}


	/* clean up */
	printf("\nShutting down.\n");
	audio_close(pcm);
	midi_close(midi);
	for (int i = 0; i < NUM_VOICES; i++){ wav_free(&samples[i]); }

	return 0;
}
