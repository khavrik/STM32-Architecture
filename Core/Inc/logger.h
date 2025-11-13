/*
 * logger.h
 *
 *  Created on: Nov 12, 2025
 *      Author: khdan
 */

#ifndef INC_LOGGER_H_
#define INC_LOGGER_H_

#include "main.h"
#include <stdio.h>
#include <stdarg.h>

void Logger_Init(UART_HandleTypeDef *huart);
void Logger_Print(const char *format, ...);
void Logger_Error(const char *format, ...);
void Logger_Info(const char *format, ...);

#endif /* INC_LOGGER_H_ */
