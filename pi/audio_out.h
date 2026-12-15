#ifndef AUDIO_OUT_H
#define AUDIO_OUT_H

#include <stdint.h>
#include <alsa/asoundlib.h>

#define AUDIO_RATE 48000
#define AUDIO_CHANNELS 1


snd_pcm_t *audio_open(const char *device, unsigned int latency_us);
int audio_write(snd_pcm_t *pcm, const int16_t *samples, int frames);
void audio_close(snd_pcm_t *pcm);

#endif
