// --------------------------------------------------------------------------
// ST7735-library (hw-specific defines and interfaces)
//
// If you want to port the library to a different platform, change this
// include (pins and ports, includes, function-map at the end of the file).
//
// Pin numbers (SPI_TFT_PORT/SPI_TFT_CS/SPI_TFT_DC/SPI_TFT_RST) and
// the MADCTL initialization value (TFT_MADCTL_INIT) are normally
// supplied by CMake. Sensible defaults are provided here only as
// fallback for stand-alone builds.
//
// Author: Bernhard Bablok
//
// https://github.com/bablokb/pico-st7735
// --------------------------------------------------------------------------

#ifndef _HW_H
#define _HW_H

#include "hardware/spi.h"
#include "pico/stdlib.h"

// ----------------------------------------------------------------
// pin and ports (usually supplied by CMake)

#ifndef SPI_TFT_PORT
#define SPI_TFT_PORT spi0
#endif

// chip-select output pin
#ifndef SPI_TFT_CS
#define SPI_TFT_CS 1
#endif

// TFT_DC output pin
#ifndef SPI_TFT_DC
#define SPI_TFT_DC 5
#endif

// TFT_RST output pin
#ifndef SPI_TFT_RST
#define SPI_TFT_RST 4
#endif

// MADCTL initialization value used by Bcmd().
// 0x00 / 0x60 / 0xC0 / 0xA0 select different orientations.
#ifndef TFT_MADCTL_INIT
#define TFT_MADCTL_INIT 0x00
#endif
// ----------------------------------------------------------------

// ----------------------------------------------------------------
// declarations
void tft_spi_init();

// ----------------------------------------------------------------
// function-map
#ifdef __delay_ms
#undef __delay_ms
#endif
#define __delay_ms(x) sleep_ms(x)

#define spiwrite(data) spi_write_blocking(SPI_TFT_PORT, &data, 1)

// CS is driven by the SPI peripheral (GPIO_FUNC_SPI in user code),
// so library-level CS toggling is a no-op.
#define tft_cs_low()
#define tft_cs_high()

#define tft_dc_low()                   \
    asm volatile("nop \n nop \n nop"); \
    gpio_put(SPI_TFT_DC, 0);           \
    asm volatile("nop \n nop \n nop")
#define tft_dc_high()                  \
    asm volatile("nop \n nop \n nop"); \
    gpio_put(SPI_TFT_DC, 1);           \
    asm volatile("nop \n nop \n nop")

#define tft_rst_low()                  \
    asm volatile("nop \n nop \n nop"); \
    gpio_put(SPI_TFT_RST, 0);          \
    asm volatile("nop \n nop \n nop")
#define tft_rst_high()                 \
    asm volatile("nop \n nop \n nop"); \
    gpio_put(SPI_TFT_RST, 1);          \
    asm volatile("nop \n nop \n nop")
// ----------------------------------------------------------------

#endif
