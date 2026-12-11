#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"

// I2C defines
// This example will use I2C0 on GPIO8 (SDA) and GPIO9 (SCL) running at 400KHz.
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define I2C_PORT i2c0
#define I2C_SDA 16
#define I2C_SCL 17
#define GPIO0 2
#define GPIO1 3
#define GPIO2 4
#define GPIO3 5
#define GPIO4 7
#define GPIO5 8
#define GPIO6 9
#define GPIO7 10
#define GPIO8 12
#define GPIO9 13
#define GPIO10 14
#define GPIO11 15
//#define GPIO12 16
//#define GPIO13 17
#define GPIO14 18
#define GPIO15 19
#define GPIO16 27
#define GPIO17 28
#define GPIO18 29
#define GPIO19 31
#define GPIO20 32
#define GPIO21 33
#define GPIO22 34
#define GPIO23 35
#define GPIO24 36
#define GPIO25 37
#define GPIO26 40
#define GPIO27 41
#define GPIO28 42
#define GPIO29 43
uint32_t last_pulse = 0; // Clk cycles since most recent pulse
uint32_t time_passed = 0;
uint32_t gain = 0;
double mu = 48;
uint8_t DAC_ADDRESS = 0x00;


void pll_configure(uint32_t target_freq){
    clock_set_system_clock_frequency(12000000);

    // Set dividers for 48000000
    pll_set_refdiv(1);
    pll_set_fbdiv(64);
    pll_set_postdiv1(4);
    pll_set_postdiv2(4);

    pll_set_lock(1); // Lock in the PLL
    while (!(pll_read_status() & PLL_LOCK)) {
        // Wait for lock
    }
    gpio_set_function(GPIO24, GPIO_FUNC_PLL);
    gpio_set_pulls(0,true, false);
}

int get_gain(uint32_t time){
    uint32_t dist = 150000*time;
    gain = exp(mu*dist)
}

void update_screen(void){ // Brandon's Stuff

}

void send_pulse(void){ // Kuhu's stuff

}

int main()
{
    stdio_init_all();

    i2c_init(I2C_PORT, 100*1000); // Initialize I2C at 100 kHz
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
    // For more examples of I2C use see https://github.com/raspberrypi/pico-examples/tree/master/i2c
    // Initialize the standard I/O (USB serial, etc.)
    gpio_init(GPIO0);
    gpio_set_dir(GPIO0, false); // true = output
    gpio_init(GPIO1);
    gpio_set_dir(GPIO1, false);
    gpio_init(GPIO2);
    gpio_set_dir(GPIO2, false);
    gpio_init(GPIO3);
    gpio_set_dir(GPIO3, false);
    gpio_init(GPIO4);
    gpio_set_dir(GPIO4, false);
    gpio_init(GPIO5);
    gpio_set_dir(GPIO5, false);
    gpio_init(GPIO6);
    gpio_set_dir(GPIO6, false);
    gpio_init(GPIO7);
    gpio_set_dir(GPIO7, false);
    gpio_init(GPIO10);
    gpio_set_dir(GPIO10, false);
    gpio_init(GPIO11);
    gpio_set_dir(GPIO11, false); // All ADC
//    gpio_init(GPIO12);
//    gpio_init(GPIO13);
    gpio_init(GPIO14);
    gpio_set_dir(GPIO14, false);
    gpio_init(GPIO15);
    gpio_set_dir(GPIO15, true); // PLL CLK 12
    gpio_init(GPIO16);
    gpio_set_dir(GPIO16, true); // LCD
    gpio_init(GPIO17);
    gpio_set_dir(GPIO17, true); // LCD
    gpio_init(GPIO18);
    gpio_set_dir(GPIO18, true); // LCD
    gpio_init(GPIO19);
    gpio_set_dir(GPIO19, true); // LCD
    gpio_init(GPIO20);
    gpio_set_dir(GPIO20, true); // LCD
    gpio_init(GPIO21);
    gpio_set_dir(GPIO21, true); // LCD
    gpio_init(GPIO22);
    gpio_set_dir(GPIO22, true); // TX_pos
    gpio_init(GPIO23);
    gpio_set_dir(GPIO23, true); // TX_neg
    gpio_init(GPIO24);
    gpio_set_dir(GPIO24, true); // PLL CLK 48
    gpio_init(GPIO25);
    gpio_set_dir(GPIO25, true); // LED
    gpio_init(GPIO26);
    gpio_set_dir(GPIO26, false); // VBAT
    gpio_init(GPIO27);
    gpio_set_dir(GPIO27, true); // TX_Damp
    gpio_init(GPIO28);
    gpio_set_dir(GPIO28, true); // TX OE
//    gpio_init(GPIO29); NC
//    gpio_set_dir(GPIO19, false); // true = output
    pll_configure(48000000);
    clock_gpio_init(24, 0, 1); // Sends system clock out gpio24 - Might need to divide or change which it reads as system clock to ensure its sending the peripheral
    // Not sure how the ADC bits will be sent over
    // For more pio examples see https://github.com/raspberrypi/pico-examples/tree/master/pio

    printf("System Clock Frequency is %d Hz\n", clock_get_hz(clk_sys));
    printf("USB Clock Frequency is %d Hz\n", clock_get_hz(clk_usb));
    // For more examples of clocks use see https://github.com/raspberrypi/pico-examples/tree/master/clocks

        // In loop: 

        // Check when the last pulse signal was sent
            // If [however recent]: send damp signal
            // If [however recent]: start increasing gain
            // If [however recent]: stop listening to ADCs and start processing data
            // If 0.01s ago: send new pulse signal
                // Start listening to ADC out pins

        // Send either tx or damp signal, if applicable
        // Record data from ADCs if applicable
        // Increment gain value ONLY on DAC clk
        // Send gain signal ONLY on DAC clk

    //Send a pulse here 
    uint32_t start_count = systick_hw->cvr;
    last_pulse = systick_hw->cvr;

    while (true) {
        time_passed = last_pulse - start_count;
        // gain as a function of time passed
        gain = get_gain(time_passed)
        // output gain on GPIO 13 -- SDA
        i2c_write_byte_raw(I2C_PORT, DAC_ADDRESS, gain)

    }
}
