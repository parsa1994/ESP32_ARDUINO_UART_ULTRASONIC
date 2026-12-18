#include <stdio.h>
#include<unistd.h>
#include<string.h>
#include"driver/uart.h"
#include"freertos/FreeRTOS.h"
#include"ssd1306.h"

#define SCL 21
#define SDA 20
#define UART_RX 4
#define UART_TX 5

void delay (int t){
    usleep(t);
}

void app_main(void)
{
    SSD1306_t oled;
    i2c_master_init(&oled, SDA, SCL, -1);
    ssd1306_init(&oled, 128, 64);
    ssd1306_clear_screen(&oled, false);

    char line[20];

    uart_driver_install(UART_NUM_1, 512, 0, 0, NULL, 0);
    uart_config_t uart_cfg = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .parity = UART_PARITY_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
        .stop_bits = UART_STOP_BITS_1,
    };
    uart_param_config(UART_NUM_1, &uart_cfg);
    uart_set_pin(UART_NUM_1, UART_TX, UART_RX, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    while (true)
    {
        uint32_t recData;
        uint8_t *ptr = (uint8_t*)&recData;
        int remain = sizeof(recData);

        while (remain > 0)
        {
            int received = uart_read_bytes(UART_NUM_1, ptr, remain, pdMS_TO_TICKS(100));
            remain -= received;
            ptr += received;
        }
        float duration = (float)recData;
        float distance = duration * 0.034f / 2.0f;
        printf("Duration = %.2f us\n", duration);
        printf("Distance = %.2f cm\n\n", distance);
        printf("*********************************\n\n");
        snprintf(line, sizeof(line), "Distance   %.2f\n", distance);

        ssd1306_clear_screen(&oled, false);
        ssd1306_display_text(&oled, 2, line, strlen(line), false);

        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}