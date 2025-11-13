/*
 * motor.c
 *
 *  Created on: Nov 12, 2025
 *      Author: khdan
 */


#include "motor.h"
#include "sensor.h"

#define TEMP_ON_THRESHOLD   35.0f
#define TEMP_OFF_THRESHOLD  30.0f

void Motor_Init(){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
}

void Motor_Ctrl(float avg_temp){
	if (avg_temp >= TEMP_ON_THRESHOLD){
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
	}
	else if (avg_temp < TEMP_OFF_THRESHOLD){
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
	}
}

void Motor_Stop(){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
}
