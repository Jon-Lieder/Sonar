#include "wav.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t read_u16(const uint8_t *p){ return (uint16_t)(p[0] + p[1] * 256); }
static uint32_t read_u32(const uint8_t *p){
	return (uint32_t)p[0]
	     + (uint32_t)p[1] * 256
	     + (uint32_t)p[2] * 65536
	     + (uint32_t)p[3] * 16777216;
}

int wav_load(const char *path, Sample *out)
{
	memset(out, 0, sizeof(*out) );

	FILE *f = fopen(path, "rb");
	if (f == NULL){ perror(path); return -1; }

	fseek(f, 0, SEEK_END);
	long size = ftell(f);
	fseek(f, 0, SEEK_SET);

	if (size < 12) { fprintf(stderr, "%s: file too small\n", path); fclose(f); return -1; }

	uint8_t *buf = malloc((size_t)size);
	if (buf == NULL ){ fclose(f); return -1; }
	if (fread(buf, 1, (size_t)size, f) != (size_t)size){
		fprintf(stderr, "%s: read error\n", path); free(buf); fclose(f); return -1;
	}
	fclose(f);

	/* Check the RIFF/WAVE header */
	if (memcmp(buf, "RIFF", 4) != 0 || memcmp(buf + 8, "WAVE", 4) != 0){
		fprintf(stderr, "%s: not a WAV file\n", path); free(buf); return -1;
	}

	/* Walk the chunks, looking for "fmt " and "data" */
	uint16_t format = 0, channels = 0, bits = 0;
	uint32_t rate = 0;
	const uint8_t *data = NULL;
	uint32_t data_bytes = 0;

	long pos = 12;
	while (pos + 8 <= size){
		const uint8_t *chunk = buf + pos;
		uint32_t chunk_size = read_u32(chunk + 4);
		const uint8_t *body = chunk + 8;
		if (pos + 8 + (long)chunk_size > size){ chunk_size = (uint32_t)(size - pos - 8);}

		if (memcmp(chunk, "fmt ", 4) == 0 && chunk_size >= 16){
			format = read_u16(body + 0);
			channels = read_u16(body + 2);
			rate = read_u32(body + 4);
			bits = read_u16(body + 14);

			/* WAVE format extensible: real format is in the sub-format field */
			if (format == 0xFFFE && chunk_size >= 26){ format = read_u16(body + 24); }
		}
		else if (memcmp(chunk, "data", 4) == 0) {
			data = body;
			data_bytes = chunk_size;
		}
		pos += 8 + chunk_size + (chunk_size & 1); /* chunks are padded to even sizes */
	}

	if (format != 1 || bits != 16 || channels < 1 || channels > 2 || !data){
		fprintf(stderr, "%s: need 16-bit PCM mono or stereo (got format %u, %u-bit, %u ch)\n",
			path, format, bits, channels);
		free(buf);
		return -1;
	}

	/* CONVERSION TO MONO 16-BIT */
	uint32_t frames = data_bytes / (2 * channels);
	int16_t *mono = malloc(frames * sizeof(int16_t));
	if (!mono){ free(buf); return -1; }

	for (uint32_t i = 0; i < frames; i++){
		const uint8_t *frame = data + (size_t)i * 2 * channels;
		if (channels == 1){
			mono[i] = (uint16_t)read_u16(frame);
		}
		else{
			int32_t left = (int16_t)read_u16(frame);
			int32_t right = (int16_t)read_u16(frame);
			mono[i] = (int16_t)((left + right) / 2 );
		}
	}

	free(buf);
	out->samples = mono;
	out->num_frames = frames;
	out->sample_rate = rate;
	return 0;
}

void wav_free(Sample *s){
	free(s->samples);
	s->samples = NULL;
	s->num_frames = 0;
}

