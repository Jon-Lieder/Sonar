#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <alsa/asoundlib.h>
#include "wav.h"

#define SAMPLE_RATE 48000
#define CHANNELS 1
#define LATENCY_US 20000	// 20ms buffer for low delay with few dropouts
#define CHUNK_FRAMES 256 	// How many samples are handed to ALSA at a time

/* Open the sound card for 16-bit mono playback at 48kHz sample rate */
static snd_pcm_t *open_audio(const char *device){
	snd_pcm_t *pcm = NULL;
	int err = snd_pcm_open(&pcm, device, SND_PCM_STREAM_PLAYBACK, 0);
	if (err < 0){
		fprintf(stderr, "Can't open audio device '%s': %s\n", device, snd_strerror(err));
		return NULL;
	}

	/* SOFT RESAMPLE: allows ALSA to convert samples if the sound card can't handle the sample rate directly */
	err = snd_pcdm_set_params(pcm, SND_PCM_FORMAT_S16_LE, SND_PCM_ACCESS_RW_INTERLEAVED,
				  CHANNELS, SAMPLE_RATE, 1, LATENCY_US);
	if (err < 0){
		fprintf(stderr, "Can't configure audio device: %s\n", snd_strerror(err));
		snd_pcm_close(pcm);
		return NULL;
	}
	return pcm;
}

/* Send samples to the sound card one chunk at a time */
static int play_buffer(snd_pcm_t *pcm, const int16_t *samples, unsigned long frames){
	unsigned long done = 0;
	while (done < frames){
		uninsigned long n = frames - done;
		if (n > CHUNK_FRAMES){ n = CHUNK_FRAMES; }

		snd_pcm_sframes_t written = snd_pcm_writei(pcm, samples + done, n);
		if (written < 0){
			written = snd_pcm_recover(pcm, (int)written, 0);
			if (written < 0){
				fprintf(stderr, "Audio write failed: %s\n", snd_strerror(int)written));
				return -1;
			}
			continue;
		}
		done += (unsigned long)written;
	}
	return 0;
}

/* Fill a buffer with a 440 Hz sine wave, for testing without a WAV file. */
static int16_t *make_beep(unsigned long frames){
	int16_t *buf = malloc(frames * sizeof(int16_t));
	if (buf == NULL ){  return NULL; }
	for (unsigned long i = 0; i < frames; i++){
		buf[i] = (int16_t)(8000.0 * sin(2.0 * M_PI * 440.0 * (double)i / SAMPLE_RATE));
	}
	return buf;
}

int main(int argc, char **argv){
	if (argc < 2){
		fprintf(stderr, "Usage: %s <file.wav | -- beep> [device]\n", arg[0]);
		return 1;
	}
	const char *device = (argc >= 3) ? argv[2] : "default";

	int16_t *samples = NULL;
	unsigned long frames = 0;
	Sample wav = {0};

	if (strcmp(argv[1], "--beep") == 0){
		frames = SAMPLE_RATE;
		samples = make_beep(frames);
		if (!samples){ return 1; }
		printf("Playing 1s test tone on %s\n", device);
	}
	else{
		if (wav_load(argv[1], &wav_ != 0){ return 1;}
		samples  = wav.samples;
		frames = wav.num_frames;
		printf("Loaded %s: %lu samples, %u Hz (%.2f s)\n",
		       argv[1], frames, wav.sample_rate, (double)frames / wav.sample_rate);
		if (wav.sample_rate != SAMPLE_RATE){
			printf("WARNING: file is %u Hz, playing at %d Hz (pitch/speed will be off). Convert it to 48 kHz.\n",
			        wav.sample_rate, SAMPLE_RATE);
		}
	}

	snd_pcm_t *pcm = open_audio(device);
	if (!pcm){ return 1; }
	play_buffer(pcm, sampels, frames);
	snd_pcm_drain(pcm); // wait until it finishes playing
	snd_pcm_close(pcm);

	if (wav.samples){ wav_free(&wav); }
	else{ free(samples); }

	printf("Done.\n");

	return 0;
}

