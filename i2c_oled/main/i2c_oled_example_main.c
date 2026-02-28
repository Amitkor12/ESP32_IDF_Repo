#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "esp_err.h"

#define TAG "SSD1306"

// I2C config
#define I2C_PORT        I2C_NUM_0
#define SDA_PIN         21
#define SCL_PIN         22
#define I2C_FREQ        100000

// SSD1306 address
#define SSD1306_ADDR    0x3C

// SSD1306 dimensions
#define WIDTH   128
#define HEIGHT  64

static i2c_master_bus_handle_t bus_handle;
static i2c_master_dev_handle_t dev_handle;

uint8_t display_buffer[WIDTH * HEIGHT];


// Send command
esp_err_t ssd1306_cmd(uint8_t cmd)
{
    uint8_t data[2];
    data[0] = 0x00; // command mode
    data[1] = cmd;

    return i2c_master_transmit(dev_handle, data, 2, -1);
}


// Send data
esp_err_t ssd1306_data(uint8_t *data, size_t len)
{
    uint8_t buffer[len + 1];
    buffer[0] = 0x40; // data mode

    memcpy(&buffer[1], data, len);

    return i2c_master_transmit(dev_handle, buffer, len + 1, -1);
}


// Initialize SSD1306
void ssd1306_init()
{
    ESP_LOGI(TAG, "Initializing SSD1306");

    ssd1306_cmd(0xAE); // display off

    ssd1306_cmd(0x20); // memory mode
    ssd1306_cmd(0x00); // horizontal mode

    ssd1306_cmd(0xB0);
    ssd1306_cmd(0xC8);

    ssd1306_cmd(0x00);
    ssd1306_cmd(0x10);

    ssd1306_cmd(0x40);

    ssd1306_cmd(0x81);
    ssd1306_cmd(0xFF);

    ssd1306_cmd(0xA1);
    ssd1306_cmd(0xA6);

    ssd1306_cmd(0xA8);
    ssd1306_cmd(0x3F);

    ssd1306_cmd(0xA4);
    ssd1306_cmd(0xD3);
    ssd1306_cmd(0x00);

    ssd1306_cmd(0xD5);
    ssd1306_cmd(0xF0);

    ssd1306_cmd(0xD9);
    ssd1306_cmd(0x22);

    ssd1306_cmd(0xDA);
    ssd1306_cmd(0x12);

    ssd1306_cmd(0xDB);
    ssd1306_cmd(0x20);

    ssd1306_cmd(0x8D);
    ssd1306_cmd(0x14);

    ssd1306_cmd(0xAF); // display ON
}


// Clear display
void ssd1306_clear()
{
    memset(display_buffer, 0x00, sizeof(display_buffer));

    for (int page = 0; page < 8; page++)
    {
        ssd1306_cmd(0xB0 + page);
        ssd1306_cmd(0x00);
        ssd1306_cmd(0x10);

        ssd1306_data(&display_buffer[WIDTH * page], WIDTH);
    }
}


// Test pattern
void ssd1306_test_pattern()
{
    memset(display_buffer, 0xFF, sizeof(display_buffer));

    for (int page = 0; page < 8; page++)
    {
        ssd1306_cmd(0xB0 + page);
        ssd1306_cmd(0x00);
        ssd1306_cmd(0x10);

        ssd1306_data(&display_buffer[WIDTH * page], WIDTH);
    }
}


void app_main()
{
    ESP_LOGI(TAG, "Initializing I2C");

    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_PORT,
        .sda_io_num = SDA_PIN,
        .scl_io_num = SCL_PIN,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .flags.enable_internal_pullup = true,
    };

    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus_handle));


    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = SSD1306_ADDR,
        .scl_speed_hz = I2C_FREQ,
    };

    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_config, &dev_handle));


    ssd1306_init();

    vTaskDelay(pdMS_TO_TICKS(500));

    ssd1306_test_pattern();

    ESP_LOGI(TAG, "Display initialized");
}
