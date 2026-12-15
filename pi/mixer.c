#include "mixer.h"

#include <stddef.h>		// NULL

void mixer_init(Mixer *mx){
	for (int v = 0; v < NUM_VOICES; v++){
		mx->voices[v].sample = NULL;
		mx->voices[v].pos    = 0;
		mx->voices[v].active = false;
	}
}


void mixer_trigger(Mixer *mx, int v, const Sample *s){
	if (v < 0 || v >= NUM_VOICES || s == NULL || s->num_frames == 0){ return; }

	mx->voices[v].sample = s;
	mx->voices[v].pos    = 0;		// Start from the beginning of the sample
	mx->voices[v].active = true;
}


void mixer_render(Mixer *mx, int16_t *out, int frames){
	for (int i = 0; i < frames; i++){
		int32_t sum = 0;		// 32 bit so that overflow cannot occur

		for (int v = 0; v < NUM_VOICES; v++){
			Voice *voice = &mx->voices[v];
			if (!voice->active){ continue; }

			sum += voice->sample->samples[voice->pos];
			voice->pos++;

			if (voice->pos >= voice->sample->num_frames){ voice->active = false; }
		}

		/* clip back into 16-bit range */
		if (sum >  32767){ sum =  32767; }
		if (sum < -32768){ sum = -32768; }
		out[i] = (int16_t)sum;
	}
}
