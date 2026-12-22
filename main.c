#include <stdio.h>
#include <stdint.h>
#include "driver/gpio.h"

#define M_SCK  12
#define M_MOSI 13
#define M_MISO 11
#define M_CS   10

#define S_SCK  1
#define S_MOSI 2
#define S_MISO 41
#define S_CS   42

uint8_t master_send = 165;
uint8_t master_got = 0;

uint8_t slave_send = 90;
uint8_t slave_got = 0;


// SOFTWARE SLAVE
uint8_t slave_transfer(void)
{
    uint8_t received_bit = gpio_get_level(S_MOSI);

    // Slave sends its next bit
    static int bit_position = 7;

    uint8_t transmit_bit =
        (slave_send >> bit_position) & 1U;

    gpio_set_level(S_MISO, transmit_bit);

    slave_got = (slave_got << 1) | received_bit;

    bit_position--;

    if (bit_position < 0)
        bit_position = 7;

    return transmit_bit;
}


// SOFTWARE MASTER
void master_transfer(void)
{
    master_got = 0;
    slave_got = 0;

    gpio_set_level(M_CS, 0);

    for (int i = 7; i >= 0; i--)
    {
        // Prepare master data
        uint8_t tx_bit = (master_send >> i) & 1U;

        gpio_set_level(M_MOSI, tx_bit);

        // Slave must be selected
        if (gpio_get_level(S_CS) == 0)
        {
            // Slave prepares MISO data
            slave_transfer();
        }

        // Rising edge
        gpio_set_level(M_SCK, 1);

        // Master reads MISO
        master_got = (master_got << 1) |
                     gpio_get_level(M_MISO);

        // Falling edge
        gpio_set_level(M_SCK, 0);
    }

    gpio_set_level(M_CS, 1);
}


void app_main(void)
{
    gpio_reset_pin(M_SCK);
    gpio_reset_pin(M_MOSI);
    gpio_reset_pin(M_MISO);
    gpio_reset_pin(M_CS);

    gpio_reset_pin(S_SCK);
    gpio_reset_pin(S_MOSI);
    gpio_reset_pin(S_MISO);
    gpio_reset_pin(S_CS);

    gpio_set_direction(M_MOSI, GPIO_MODE_OUTPUT);
    gpio_set_direction(M_SCK, GPIO_MODE_OUTPUT);
    gpio_set_direction(M_CS, GPIO_MODE_OUTPUT);
    gpio_set_direction(M_MISO, GPIO_MODE_INPUT);

    gpio_set_direction(S_MOSI, GPIO_MODE_INPUT);
    gpio_set_direction(S_SCK, GPIO_MODE_INPUT);
    gpio_set_direction(S_CS, GPIO_MODE_INPUT);
    gpio_set_direction(S_MISO, GPIO_MODE_OUTPUT);

    gpio_set_level(M_SCK, 0);
    gpio_set_level(M_CS, 1);

    master_transfer();

    printf("\nSPI RESULT\n");

    printf("Master Sent : %u\n", master_send);
    printf("Master Got  : %u\n", master_got);

    printf("Slave Sent  : %u\n", slave_send);
    printf("Slave Got   : %u\n", slave_got);
}