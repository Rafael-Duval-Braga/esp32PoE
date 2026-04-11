
//fonte para arender ledc: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/ledc.html
//video que explica: https://www.youtube.com/live/FgB_9SosZ0U?si=B82OHgjBjtcl9bQM
//playlist para esp32 https://youtube.com/playlist?list=PLEkoGrN4bx1DlrowRkUy2ivQxSrXEQTtJ&si=4wp-YuwPJ8v2TNb5

//Proximo passo: implementar controle de duty cycle de acordo com um valor analogico lido de um potenciometro.

//Objetivo principal: realizar um controle de um buck converter com current-control-mode.
//Fontes current-mode: https://www.ti.com/lit/an/snva555/snva555.pdf?ts=1775804405435
//https://www.youtube.com/watch?v=foSPHrgH7jA


#include <stdio.h> 
#include "driver/ledc.h"
#include "esp_err.h"


// -- Mapeamento de HW
#define LEDC_TIMER      LEDC_TIMER_0        //ultiliza timero0
#define LEDC_MODE       LEDC_LOW_SPEED_MODE //modo de baixa velocidade
#define LEDC_OUTPUT_IO  (14)                //saida no gpio 13
#define LEDC_CHANNEL    LEDC_CHANNEL_0      //canal ultilizado 0
#define LEDC_DUTY_RES   LEDC_TIMER_13_BIT   //set duty resolution to 13 bits, as 2^13 = 8192, so the range of duty will be [0, 8191]
#define LEDC_DUTY       (4095)              //50% do duty (4095 é o valor máximo para 13 bits, ou seja, 8191, então 50% é 4095)
#define LEDC_FREQUENCY  (5000)              //frequencia de 5 kHz




// -- desenvolvimento das funcoes

void pwm_init(void)
{

    ledc_timer_config_t pwm_timer = {

        .speed_mode         = LEDC_MODE,            
        .timer_num          = LEDC_TIMER,           
        .duty_resolution    = LEDC_DUTY_RES,        
        .freq_hz            = LEDC_FREQUENCY,       
        .clk_cfg            = LEDC_AUTO_CLK         //configuração automática do clock

    };
    ESP_ERROR_CHECK(ledc_timer_config(&pwm_timer));


    ledc_channel_config_t pwm_ch = {

        .speed_mode     = LEDC_MODE,                
        .channel        = LEDC_CHANNEL,             
        .timer_sel      = LEDC_TIMER,               
        .intr_type      = LEDC_INTR_DISABLE,        //desabilita interrupção
        .gpio_num       = LEDC_OUTPUT_IO,           
        .duty           = 0,                        //duty inicial de 0
        .hpoint         = 0                         //hpoint inicial de 0
    
    };
    ESP_ERROR_CHECK(ledc_channel_config(&pwm_ch));


}   //end pwm_init

void app_main(void)
{

    //chama a funcao de inicialização do pwm
    pwm_init();

    //seta o duty para 50% 
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, LEDC_DUTY)); 

    //atualiza o duty para o valor definido acima
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LEDC_CHANNEL)); 

    while(1) {
        //loop infinito para manter o programa rodando
    }


}   //end main