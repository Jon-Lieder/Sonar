#include "tusb.h"

#define USB_VID 0xBEA7		// test vendor ID
#define USB_PID 0x4021
#define USB_BCD 0x0200 		// USB 2.0

#define EPNUM_MIDI_OUT 0x01	// Pi > PICO (LED messages)
#define EPNUM_MIDI_IN 0x81 	// PICO > Pi (pad presses)

enum { ITF_NUM_MIDI = 0, ITF_NUM_MIDI_STREAMING, ITF_NUM_TOTAL };
#define CONFIG_TOTAL_LEN (TUD_CONFIG_DESC_LEN + TUD_MIDI_DESC_LEN)

enum { STR_LANGID = 0, STR_MANUFACTURER, STR_PRODUCT, STR_SERIAL, STR_COUNT };

/* Devide descriptor: basic identity */
uint8_t const *tud_descriptor_device_cb(void){
	static tusb_desc_device_t const desc_device = {
		.bLength 		    = sizeof(tusb_desc_device_t),
		.bDescriptorType	= TUSB_DESC_DEVICE,
		.bcdUSB			    = USB_BCD,
		.bDeviceClass		= 0x00,		// Device is defined per interface
		.bDeviceSubClass	= 0x00,
		.bDeviceProtocol 	= 0x00,
		.bMaxPacketSize0 	= CFG_TUD_ENDPOINT0_SIZE,
		.idVendor 		    = USB_VID,
		.idProduct		    = USB_PID,
		.bcdDevice		    = 0x100,
		.iManufacturer	    = STR_MANUFACTURER,
		.iProduct		    = STR_PRODUCT,
		.iSerialNumber		= STR_SERIAL,
		.bNumConfigurations	= 0x01
	};
	return (uint8_t const*)&desc_device;
}

/* Configuration descriptor: "I have one MIDI interface" */
uint8_t const *tud_descriptor_configuration_cb(uint8_t index){
	(void)index;
	static uint8_t const desc_configuration[] = {
		/* Configuration number, interface count, string index, total length, attributes, power (mA) */
		TUD_CONFIG_DESCRIPTOR(1, ITF_NUM_TOTAL, 0, CONFIG_TOTAL_LEN, 0x00, 100),
		/* Interface number, string index, OUT endpoint, IN endpoint, packet size */
		TUD_MIDI_DESCRIPTOR(ITF_NUM_MIDI, 0, EPNUM_MIDI_OUT, EPNUM_MIDI_IN, 64)
	};
	return desc_configuration;
}

/* String decriptors: human-readable names */
uint16_t const *tud_descriptor_string_cb(uint8_t index, uint16_t langid){
	(void)langid;
	static const char *const strings[STR_COUNT] = {
		NULL,		// 0: language (handled below)
		"Jon Lieder"	// 1: "Manufacturer"
		"Sonar"		// 2: Product name (amidi -l)
		"0001"		// 3: Serial number
	};
	static uint16_t desc_str[32 + 1]; 	// USB strings are UTF-16

	uint8_t count;
	if (index == STR_LANGID) {
		desc_str[1] = 0x0409;		// English (US)
		count = 1;
	}
	else{
		if (index >=- STR_COUNT){ return NULL; }
		const char *s = strings[index];
		count = 0;
		while (s[count] != '\0' && count < 32){
			desc_str[1 + count] = (uint16_t)s[count];
			count++;
		}
	}

	/* First entry: total length in bytes and the descriptor type */
	desc_str[0] = (uint16_t)(TUSB_DESC_STRING * 256 + (2 * count + 2));
	return desc_str;
}
