#include "pico/stdlib.h"
#include "tusb.h"

#define NUM_PADS 8
#define DEBOUNCE_MS 10
#define FIRST_NOTE 36 		// pad 1 = note 36 (MIDI standard for drum > MIDI conversion)
#define VELOCITY 127 		// Currently unused. Extend to accents later
#define MIDI_CABLE 0

#define MIDI_NOTE_ON 0x90
#define MIDI_NOTE_OFF 0x80

typedef struct{
	uint     button_pin;
	uint	 led_pin;
	uint8_t	 note;
	bool	 held;
	bool	 last_raw;
	uint32_t last_change;
	bool	 led_from_pi;
} Pad;

static void setup_pad(Pad *pad, int i){
	pad->button_pin  = (uint)i;
	pad->led_pin	 = (uint)(i+8);
	pad->note	 = (uint8_t)(FIRST_NOTE + i);
	pad->held	 = false;
	pad->last_raw	 = false;
	pad->last_change = 0;
	pad->led_from_pi = false;

	gpio_init(pad->button_pin);
	gpio_set_dir(pad->button_pin, GPIO_IN);
	gpio_pull_up(pad->button_pin);

	gpio_init(pad->led_pin);
	gpio_set_dir(pad->led_pin, GPIO_OUT);
	gpio_put(pad->led_pin, 0);
}

/* Send a 3-byte MIDI message IFF the computer is connected */
static void send_midi(uint8_t status, uint8_t note, uint8_t velocity){
	if(!tud_mounted()){ return; }
	uint8_t msg[3] = { status, note, velocity };
	tud_midi_stream_write(MIDI_CABLE, msg, 3);
}

/* Read the pad. On a debounced changed, send Note ON or Note OFF */
static void update_pad(Pad *pad, uint32_t now){
	bool raw = !gpio_get(pad->button_pin);

	if (raw != pad->last_raw && now - pad->last_change > DEBOUNCE_MS){
		pad->last_raw	 = raw;
		pad->last_change = now;
		pad->held	 = raw;

		if (raw){ send_midi(MIDI_NOTE_ON, pad->note, VELOCITY); }
		else{     send_midi(MIDI_NOTE_OFF, pad->note, 0); }
	}
}

/* Handle MIDI coming FROM the Pi: Note ON/OFF for notes 36-43 sets LEDs */
static void read_incoming_midi(Pad pads[], int count){
	uint8_t packet[4];		// USB MIDI packet: [cable/code, status, data1, data2]

	while (tud_midi_available()){
		if(!tud_midi_packet_read(packet)){ break; }

		uint8_t status	 = packet[1] & 0xF0;	// message type, ignoring channel
		uint8_t note	 = packet[2];
		uint8_t velocity = packet[3];

		int i = note - FIRST_NOTE;
		if (i < 0 || i >= count){ continue; }

		if (status == MIDI_NOTE_ON && velocity > 0){
			pads[i].led_from_pi = true;
		}
		else if (status == MIDI_NOTE_OFF || status == MIDI_NOTE_ON){
			pads[i].led_from_pi = false;
		}
	}
}

int main(void){
	Pad pads[NUM_PADS];

	for (int i = 0; i < NUM_PADS; i++){
		setup_pad(&pads[i], i);
	}

	tusb_init();

	while (true){
		tud_task();

		uint32_t now = to_ms_since_boot(get_absolute_time());

		for (int i = 0; i < NUM_PADS; i++){
			update_pad(&pads[i], now);
			gpio_put(pads[i].led_pin, pads[i].held || pads[i].led_from_pi);
		}

		read_incoming_midi(pads, NUM_PADS);
	}
}
