#include "pico/stdlib.h"

#define NUM_PADS 8
#define DEBOUNCE_MS 10



typedef struct{
    uint button_pin;
    uint led_pin;
    bool step_on;
    bool last_pressed;
    uint32_t last_change;
} Pad;


static void setup_pad(Pad *pad){
    gpio_init(pad->button_pin);
    gpio_set_dir(pad->button_pin, GPIO_IN);
    gpio_pull_up(pad->button_pin);

    gpio_init(pad->led_pin);
    gpio_set_dir(pad->led_pin, GPIO_OUT);
    gpio_put(pad->led_pin, 0);
}


static bool pad_just_pressed(Pad *pad, uint32_t now){
    bool pressed = !gpio_get(pad->button_pin);

    if (pressed != pad->last_pressed && now - pad->last_change > DEBOUNCE_MS){
        pad->last_pressed = pressed;
        pad->last_change = now;
        return pressed;
    }
    
    return false;

}


int main(void){
    Pad pads[NUM_PADS];

    for(int i = 0; i < NUM_PADS; i++){
        pads[i] = (Pad){ .button_pin = i, .led_pin = i + 8 };
        setup_pad(&pads[i]);
    }

    while(true){
        uint32_t now = to_ms_since_boot(get_absolute_time());

        for (int i = 0; i < NUM_PADS; i++){
            if(pad_just_pressed(&pads[i], now)){
                pads[i].step_on = !pads[i].step_on;
            }
            gpio_put(pads[i].led_pin, pads[i].step_on);
        }

    sleep_ms(1);

    }
}
