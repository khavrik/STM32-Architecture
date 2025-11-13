/*
 * sensor.c
 *
 *  Created on: Nov 12, 2025
 *      Author: khdan
 */

#include "sensor.h"
#include <stdio.h>
#include "logger.h"
#include "system_state.h"

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart1;
extern TIM_HandleTypeDef htim3;

volatile bool new_data_ready;
volatile bool maint_mode;
static uint16_t adc_value_dma;
bool sensor_failed[NUM_SENSORS] = {false};
uint8_t fail_count[NUM_SENSORS] = {0};
float temps[NUM_SENSORS] = {0};

static bool check_adc(uint16_t val) {
    return (val > 50 && val < 4000);
}

static float read_temperature(uint16_t adc) {
    return (adc * 3.3f / 4095.0f - 0.5f) * 100.0f;
}

void MUX_SetChannel(uint8_t ch){
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, (ch & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, (ch & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}


void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc) {
    static uint8_t channel = 0;

    if (!check_adc(adc_value_dma))
        fail_count[channel]++;
    else {
        temps[channel] = read_temperature(adc_value_dma);
        fail_count[channel] = 0;
    }

    if (fail_count[channel] >= MAX_FAILS)
        sensor_failed[channel] = true;
    if (sensor_failed[0] && !sensor_failed[2]) temps[0] = temps[2];
    if (sensor_failed[1] && !sensor_failed[2]) temps[1] = temps[2];

    // ⚡ Добавляем вывод температуры по UART
    new_data_ready = true;
    channel = (channel + 1) % NUM_SENSORS;
    MUX_SetChannel(channel);

}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == USER_Pin)
    {

        maint_mode = !maint_mode;

        if (maint_mode)
        {
        	System_SetState(STATE_MAINTENANCE);;
            Logger_Info("Maintenance Mode ON");
        }
        else
        {
        	System_SetState(STATE_NORMAL);
            Logger_Info("Maintenance Mode OFF");
        }
    }
}


void Sensors_Init(void) {
		HAL_TIM_Base_Start(&htim3);
		HAL_ADC_Start_DMA(&hadc1, (uint32_t*)&adc_value_dma, 1);
}

void Sensors_StopDMA(void) {
    HAL_ADC_Stop_DMA(&hadc1);
    HAL_TIM_Base_Stop(&htim3);
}

float Sensors_GetAverage(void) {
    float sum = 0; uint8_t ok = 0;
    for (int i = 0; i < 2; i++) {
            sum += temps[i];
            ok++;
    }
    return ok ? sum / ok : 0;
}

bool Sensor_IsFailed(uint8_t id) {
    return sensor_failed[id];
}
