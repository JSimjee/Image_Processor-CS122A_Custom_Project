#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/spi.h"
#include <vector>

// Send lower half of char to FPGA over SPI
// std::vector<uint16_t> LEDPattern0 = {0b000000000001, 0b000000000011, 0b000000000111, 0b000000001111, 0b000000011111, 0b000000111111, 0b000001111111, 0b000011111111, 0b000111111111, 0b001111111111, 0b011111111111, 0b111111111111};
// std::vector<uint16_t> LEDPattern1 = {0b01010101, 0b10101010, 0b01010101, 0b10101010, 0b01010101, 0b10101010, 0b01010101, 0b10101010, 0b01010101, 0b10101010, 0b01010101, 0b10101010};

#define SPI0_SCK 2
#define SPI0_TX 3

// Testing all of one color
// const uint8_t mem[16][16] = {
//     {0x00, 0x00, 0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00},
//     {0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00}
// };
// C0 should be Red, it's Green
// 30 should be Green, it's Blue
// 0C should be Blue, it's Red

uint16_t mem[272][480] = {0};

void makeArray() { // Written using AI
    // 12 strips of color, each 40 pixels wide (480 total)
    // Strip order: R0, R1, R2, R3, G0, G1, G2, G3, B0, B1, B2, B3
    
    uint16_t red_shades[4] = {
        0x4000,  // Dark red   (R=2, G=0, B=0)  - 010 000000 00000
        0x8000,  // Medium red (R=4, G=0, B=0)  - 100 000000 00000
        0xC000,  // Bright red (R=6, G=0, B=0)  - 110 000000 00000
        0xF800   // Full red   (R=31, G=0, B=0) - 11111 000000 00000
    };
    
    uint16_t green_shades[4] = {
        0x0200,  // Dark green   (R=0, G=2, B=0)  - 00000 000010 00000
        0x0400,  // Medium green (R=0, G=4, B=0)  - 00000 000100 00000
        0x0600,  // Bright green (R=0, G=6, B=0)  - 00000 000110 00000
        0x07E0   // Full green   (R=0, G=63, B=0) - 00000 111111 00000
    };
    
    uint16_t blue_shades[4] = {
        0x0010,  // Dark blue   (R=0, G=0, B=2)  - 00000 000000 00010
        0x0020,  // Medium blue (R=0, G=0, B=4)  - 00000 000000 00100
        0x0030,  // Bright blue (R=0, G=0, B=6)  - 00000 000000 00110
        0x001F   // Full blue   (R=0, G=0, B=31) - 00000 000000 11111
    };
    
    for (int row = 0; row < 272; row++) {
        for (int strip = 0; strip < 12; strip++) {
            uint16_t color;
            
            if (strip < 4) {
                // Red strips (0-3)
                color = red_shades[strip];
            } else if (strip < 8) {
                // Green strips (4-7)
                color = green_shades[strip - 4];
            } else {
                // Blue strips (8-11)
                color = blue_shades[strip - 8];
            }
            
            // Fill the 40-pixel wide strip
            for (int col = 0; col < 40; col++) {
                mem[row][strip * 40 + col] = color;
            }
        }
    }
}

// void TopLeft() {
//     for (int i = 0; i < 16; i++){
//         for (int j = 0; j < 16; j++){
//             spi_write_blocking(spi0, &mem[i][j], 1);
//         }
//     }
// }

// void TopRight() {
//     for (int i = 15; i >= 0; i--){
//         for (int j = 0; j < 16; j++){
//             spi_write_blocking(spi0, &mem[i][j], 1);
//         }
//     }
// }

// void BottomRight() {
//     for (int i = 15; i >= 0; i--){
//         for (int j = 15; j >= 0; j--){
//             spi_write_blocking(spi0, &mem[i][j], 1);
//         }
//     }
// }

// void BottomLeft() {
//     for (int i = 0; i < 16; i++){
//         for (int j = 15; j >= 0; j--){
//             spi_write_blocking(spi0, &mem[i][j], 1);
//         }
//     }
// }

// enum States {Start, STopLeft, STopRight, SBottomRight, SBottomLeft} state;
// bool Tick(struct repeating_timer *t) {
//     switch(state) {
//         case Start:
//             state = STopLeft;
//             break;
//         case STopLeft:
//             TopLeft();
//             state = STopRight;
//             break;
//         case STopRight:
//             TopRight();
//             state = SBottomRight;
//             break;
//         case SBottomRight:
//             BottomRight();
//             state = SBottomLeft;
//             break;
//         case SBottomLeft:
//             BottomLeft();
//             state = STopLeft;
//             break;
//     }
//     return true;
// }

bool BitmapTopLeft(struct repeating_timer *t) {
    for (int i = 0; i < 16; i++){
        for (int j = 0; j < 16; j++){
            spi_write16_blocking(spi0, &mem[i][j], 1);
        }
    }
    return true;
}

int main()
{
    stdio_init_all();

    // SPI initialisation. This example will use SPI at 1MHz.
    spi_init(spi0, 1000 * 1000); // 1MHz
    spi_set_format(spi0, 16, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    gpio_set_function(SPI0_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(SPI0_TX, GPIO_FUNC_SPI);
    
    makeArray();
    
    struct repeating_timer timer;
    add_repeating_timer_ms(-500, BitmapTopLeft, NULL, &timer);
    while (1) {}
}