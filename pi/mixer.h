#ifndef MIXER_H
#define MIXER_H

#include <stdbool.h>
#include <stdint.h>
#include "wav.h"

#define NUM_VOICES 8

/* One voice plays one sample from start to finish */
typedef struct{
	const Sample *sample;	// Which sound this voice plays
	uint32_t pos;		// Next sample index to play
	bool active; 		// Is it currently playing?
} Voice;


/* The mixer: 8 voices total, 1 voice per pad */
typedef struct{
	Voice voices[NUM_VOICES];
} Mixer;

void mixer_init(Mixer *mx);
void mixer_trigger(Mixer *mx, int v, const Sample *s);
void mixer_render(Mixer *mx, int16_t *out, int frames);


#endif
