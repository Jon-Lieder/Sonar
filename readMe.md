# SONAR

A sample-based, 8-voice digital drum machine built around a Raspberry Pi 3 and a Raspberry Pi Pico 2, written in C.

Inspired by classic step sequencers like the TR-909: eight mechanical-switch pads, each with an LED, play sounds live and (in progress) drive a step sequencer with 8 pages per sound.

![Prototype photo](docs/prototype.jpg)

## Features

**Working now**
- 8 pads (Cherry MX Brown switches on Adafruit NeoKey breakouts), each with its own LED
- Finger drumming: press a pad and its sample plays immediately
- 8 voices mixed in real time; hitting a pad again restarts its sound
- The Pico appears as a standard USB MIDI device, so no driver is needed

**Planned**
- Step sequencer: 8 pages (8 measures) of 8 eighth-note steps per sound
- Each step press cycles through 16th-note pairs: `- -`, `x -`, `- x`, `x x`
- Each sound loops only up to its last page with notes
- Play, Select and Shift buttons (hold Select + pad to pick a sound; tap Select to return to play mode)
- Per-sound volume, pitch and decay knobs; tempo encoder
- No pattern saving in version 1 (resets on power-off)

## Architecture

The Pico reports what was pressed; the Pi decides what happens and makes the sound.

| Board | Role |
|---|---|
| **Pico 2** | Debounces the pads, sends USB MIDI Note On/Off (notes 36–43), and lights LEDs (when a pad is held or when the Pi sends a note back) |
| **Raspberry Pi 3** | Loads the WAV samples, reads MIDI from the Pico, mixes 8 voices, and plays audio through ALSA to a USB audio adapter. Will also run the sequencer and clock |

Signal flow: pad → Pico GPIO → USB MIDI → Pi (ALSA rawmidi) → MIDI parser → mixer → ALSA → USB audio → headphones

## Repository layout

| Path | Contents |
|---|---|
| `pi/` | Pi 3 code: `sonar.c` (main), `wav`, `mixer`, `audio_out`, `midi_in`, `play_wav.c` (test tool), `Makefile` |
| `pico/` | Pico 2 firmware: `pads_midi.c`, `usb_descriptors.c`, `tusb_config.h`, `CMakeLists.txt` |
| `Samples/` | 16-bit, 48 kHz WAV files, one per pad |

## Building

**Pi 3** (needs `libasound2-dev`)

cd pi && make
./sonar ../Samples plughw:CARD=Device,DEV=0


**Pico 2** (needs the Pico SDK with `PICO_SDK_PATH` set)

cd pico && mkdir -p build && cd build
cmake .. && make pads_midi

Hold BOOTSEL, plug in the Pico, and copy `pads_midi.uf2` to the drive that appears.

## Status

- [x] Parts sourced and prototype built (Dec 2026)
- [x] Sample playback on the Pi 3 (WAV loading, ALSA output)
- [x] Pad scanning and LEDs on the Pico 2
- [x] Pads → USB MIDI → Pi → sound (finger drumming)
- [ ] Play/Select/Shift buttons, clock, and step sequencer
- [ ] Volume, pitch and decay knobs
- [ ] Tempo encoder
- [ ] Shift functions (to be decided)

## Future roadmap

- **Sampler:** isolate percussive hits from full, polyphonic recordings (source separation, transient detection) and load them as playable voices

## Build log

Design notes and progress are in [`engineeringJournal.txt`](engineeringJournal.txt).
