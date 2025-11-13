/*
 * system_state.h
 *
 *  Created on: Nov 12, 2025
 *      Author: khdan
 */

#ifndef INC_SYSTEM_STATE_H_
#define INC_SYSTEM_STATE_H_

#include "main.h"
#include "sensor.h"
#include "motor.h"
#include "logger.h"

typedef enum {
    STATE_NORMAL,
    STATE_MAINTENANCE,
    STATE_ERROR
} SystemState;

void System_Init(void);
void System_Update(void);
void System_SetState(SystemState new_state);


#endif /* INC_SYSTEM_STATE_H_ */
