/*
 * motor.h
 *
 *  Created on: Nov 12, 2025
 *      Author: khdan
 */

#ifndef INC_MOTOR_H_
#define INC_MOTOR_H_
#include "main.h"


void Motor_Init(void);
void Motor_Ctrl(float avg_temp);
void Motor_Stop();

#endif /* INC_MOTOR_H_ */
