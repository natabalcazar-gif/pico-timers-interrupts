#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"
#include "hardware/irq.h" //Libreria para interrupciones

// LED pin is GPIO 14
#define LED_PIN 14
// Button pin is GPIO 16
#define BUTTON_PIN 16

// LED state, counters
int led_state = 0;
int count = 0;
int interrupt_count = 0;

// Callback function for the repeating timer
bool repeating_timer_callback(struct repeating_timer *t) //lee la informacion del puntero
{
    // Led state is toggled
    led_state = 1 - led_state; //modifica el estado del led

    // Increase the counter
    count++;
    // Set the LED state
    gpio_put(LED_PIN,led_state);

    // Print the counter
    printf("LED toggled: %d\n",count);

    return true; //verificar si el callback si termino con exito
}

// Callback function for the button press
void button_pressed(uint gpio, uint32_t events)
{
    // Increase the interrupt counter
    interrupt_count++;

    // Print the button press
    printf("Button pressed on gpio: %d, and the event: %d, and interruptions: %d \n",gpio,events, interrupt_count);
}

int main()
{
    stdio_init_all();

    // Set up our LED
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT); //led como salida

    // Set up our button
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN); //pulsador como entrada
    gpio_pull_up(BUTTON_PIN); //Activacion de pull up

    struct repeating_timer timer; //Creacion del timer
    // add_repeating_timer_ms(time_ms, callback_fn, user_data, timer_pointer ) 
    // function is used to add a repeating timer to the system
    add_repeating_timer_ms(500,repeating_timer_callback,NULL,&timer);   //cada cuanto se ejecuta el timer y crea un puntero(timer)
    
    // gpio_set_irq_enabled_with_callback(BUTTON_PIN,GPIO_IRQ_EDGE_RISE || GPIO_IRQ_EDGE_FALL, true, &button_pressed);

    gpio_set_irq_enabled_with_callback(BUTTON_PIN,GPIO_IRQ_EDGE_RISE, true, &button_pressed);
                                    //se habilita para el boton  y la otra define el modo de accion
                                    //cuando la señal pasa de bajo a bajo

    while (true) {

        // This is a tight loop that does nothing, it is just to keep the program running
        tight_loop_contents();
    }
    return 0;
}