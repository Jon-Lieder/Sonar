#include "pico/stdlib.h"

#define TEST_LED_PIN 13

int main(void){
    gpio_init(TEST_LED_PIN);
    gpio_set_dir(TEST_LED_PIN, GPIO_OUT);
    
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    while(true){
        gpio_put(TEST_LED_PIN, 1);
        gpio_put(PICO_DEFAULT_LED_PIN, 1);
        sleep_ms(500);
        gpio_put(TEST_LED_PIN, 0);
        gpio_put(PICO_DEFAULT_LED_PIN, 0);
        sleep_ms(500);

    }

}
