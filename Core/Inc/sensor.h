#include "main.h"
#include <stdbool.h>

#define NUM_SENSORS 3
#define MAX_FAILS   2

extern volatile bool new_data_ready;
extern volatile bool maint_mode;

void Sensors_Init(void);
void Sensors_StopDMA(void);
float Sensors_GetAverage(void);
bool Sensor_IsFailed(uint8_t id);
