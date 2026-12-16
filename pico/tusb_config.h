#ifndef TUSB_CONFIG_H
#define TUSB_CONFIG_H

#ifndef BOARD_TUD_RHPORT
#define BOARD_TUD_RHPORT 0		                // PICO 2 only has one USB port
#endif

#ifndef CFG_TUSB_OS
#define CFG_TUSB_OS OPT_OS_NONE		            // no RTOS (the SDK may set its own)
#endif

#define CFG_TUD_ENABLED 1		                // Act as a USB device
#define CFG_TUSB_RHPORT0_MODE OPT_MODE_DEVICE   // usb port 0 runs in device mode
#define CFG_TUD_ENDPOINT0_SIZE 64

/* Which USB classes to include */
#define CFG_TUD_CDC 0
#define CFG_TUD_MSC 0
#define CFG_TUD_HID 0
#define CFG_TUD_MIDI 1
#define CFG_TUD_VENDOR 0


/* MIDI buffer sizes (bytes) */
#define CFG_TUD_MIDI_RX_BUFSIZE 64
#define CFG_TUD_MIDI_TX_BUFSIZE 64

#endif

