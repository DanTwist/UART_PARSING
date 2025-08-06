#include <stdio.h>
#include <stdlib.h>
#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "ssd1306.h"
#include "font8x8_basic.h"
#include "parsers_manager.h"

///*
SSD1306_t dev;
parsers_manager Manager;

char copy_buff[NMEA_MAX_LENGTH+1];

#define BUF_SIZE 1024
#define GPS_UART UART_NUM_2

//creating queue for UART events
static QueueHandle_t uart_queue;

void uart_receiving_task(void *)
{
    uart_event_t event;

    while(1){
        if(xQueueReceive(uart_queue, &event, portMAX_DELAY)){
            switch(event.type)
            {
                case UART_PATTERN_DET:{
                    int pos = uart_pattern_pop_pos(GPS_UART);

                    if(pos==-1){
                        uart_flush_input(GPS_UART);
                    }
                    else{
                        int data_lenght = uart_read_bytes(GPS_UART, copy_buff, pos+1, 100);
                        copy_buff[data_lenght]='\0';
                        nmea_base *result = Manager.Process(copy_buff);
                        if(result==NULL){
                        }
                        else{
                            result->Show();
		                    ssd1306_scroll_text(&dev, result->GetType(), strlen(result->GetType()), false);
                        }
                        delete result;
                    }
                    break;
                }
                case UART_FIFO_OVF:{
                    uart_flush_input(GPS_UART);
                    xQueueReset(uart_queue);
                    break;
                }
                case UART_BUFFER_FULL:{
                    uart_flush_input(GPS_UART);
                    xQueueReset(uart_queue);
                    break;
                }
                default:{
                    ssd1306_clear_screen(&dev, false);
                    ssd1306_display_text(&dev, 3, "FUCK", sizeof("FUCK"), true);
                    break;
                }
            }
        }
    }
}
//*/
extern "C"{
    void app_main()
    {
        ///*        
        //ssd1306 screen setup
        i2c_master_init(&dev, CONFIG_SDA_GPIO, CONFIG_SCL_GPIO, CONFIG_RESET_GPIO);
        ssd1306_init(&dev, 128, 64);
        ssd1306_clear_screen(&dev, false);
        ssd1306_contrast(&dev, 0xff);

        char* txt = "-NMEA SENTENCES-";
        ssd1306_display_text(&dev, 0, txt, strlen(txt), true);
        ssd1306_software_scroll(&dev, 7, 1);

        //uart setup
        uart_config_t uart_config = {
            .baud_rate = 9600,
            .data_bits = UART_DATA_8_BITS,
            .parity = UART_PARITY_DISABLE,
            .stop_bits = UART_STOP_BITS_1,
            .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        };
        //this command will also automaticlly create qeue that stores uart events
        uart_driver_install(UART_NUM_2, BUF_SIZE, 0, 20, &uart_queue, 0);
        uart_param_config(UART_NUM_2, &uart_config);
        uart_set_pin(UART_NUM_2, 19, 23, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

        //enable pattern detection
        uart_enable_pattern_det_baud_intr(UART_NUM_2, '\n', 1, 1, 0, 0);
        //uart_pattern_queue_reset(UART_NUM_1, 20);

        //starting task that will listen to UART events from UART's queue
        xTaskCreate(uart_receiving_task, "UART receiving task", 2048, NULL, 12, NULL);
        //*/
        /*
        parsers_manager Manager;
        char sentence[] = "$GPTXT,01,01,02,ANTSTATUS=OK*3B\r\n";
        nmea_base *data = Manager.Process(sentence);
        if(data==NULL){
            printf("BLYAT'");
        }
        else{
            data->Show();
        }
        delete data;
        */
    }
}