/*
 * system_state.c
 *
 *  Created on: Nov 12, 2025
 *      Author: khdan
 */

#include "system_state.h"

static SystemState current_state = STATE_NORMAL;

void System_Init(){
	Sensors_Init();
	Motor_Init();
}

void System_SetState(SystemState new_state){
	current_state = new_state;
	Logger_Info("STATE CHANGE: %d -> %d", current_state, new_state);
	switch (current_state) {
	        case STATE_MAINTENANCE:
	            Motor_Stop();
	            Sensors_StopDMA();
	            break;
	        case STATE_NORMAL:
	            Sensors_Init();
	            break;
	        case STATE_ERROR:
	            Motor_Stop();
	            Logger_Error("Critical sensor failure!");
	            break;
	    }
}


void System_Update(void) {
    // FSM behavior
    switch (current_state) {
        case STATE_NORMAL:
            if (new_data_ready) {
                new_data_ready = false;
                float avg = Sensors_GetAverage();
                Logger_Info("TEMP: %.1fC", avg);
                Motor_Ctrl(avg);
            }
            break;

        case STATE_MAINTENANCE:

            break;

        case STATE_ERROR:
            // Попробуем восстановиться, если датчик снова ожил
            if (!Sensor_IsFailed(0) && !Sensor_IsFailed(1))
                System_SetState(STATE_NORMAL);
            break;
    }
}
