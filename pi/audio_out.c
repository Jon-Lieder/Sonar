#include "audio_out.h"

#include <stdio.h>

snd_pcm_t *audio_open(const char *device, unsigned int latency_us){
	snd_pcm_t *pcm = NULL;
	int err = snd_pcm_open(&pcm, device, SND_PCM_STREAM_PLAYBACK, 0);
	if (err < 0){
		fprintf(stderr, "Can't open audio device '%s': %s\n", device, snd_strerror(err));
		return NULL;
	}

	/* soft_resample = 1: let ALSA convert if the sound card can't handle intended format correctly */
	err = snd_pcm_set_params(pcm, SND_PCM_FORMAT_S16_LE, SND_PCM_ACCESS_RW_INTERLEAVED, AUDIO_CHANNELS, AUDIO_RATE, 1, latency_us);
	if (err < 0){
		fprintf(stderr, "Can't configure audio device: %s\n", snd_strerror(err));
		snd_pcm_close(pcm);
		return NULL;
	}
	return pcm;
}


int audio_write(snd_pcm_t *pcm, const int16_t *samples, int frames){
	int done = 0;
	while (done < frames) {
		snd_pcm_sframes_t n = snd_pcm_writei(pcm, samples + done, (snd_pcm_uframes_t)(frames - done));
		if ( n < 0 ){
			// Recover and rety if late feeding the sound card
			n = snd_pcm_recover(pcm, (int)n, 1);
			if (n < 0) {
				fprintf(stderr, "Audio write failed: %s\n", snd_strerror((int)n));
				return -1;
			}
			continue;
		}
		done += (int)n;
	}
	return 0;
}


void audio_close(snd_pcm_t *pcm){
	if (pcm == NULL){ return; }
	snd_pcm_drain(pcm);
	snd_pcm_close(pcm);
}
