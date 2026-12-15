#ifndef WAV_H
#define WAV_H

#include <stdint.h>


typedef struct{
	int16_t *samples;
	uint32_t num_frames;
	uint32_t sample_rate;
} Samples;


int wav_load(const char *path, Sample *out);
void wav_free(Sample *s);

#endif
