/*
 * logger.c
 *
 *  Created on: Nov 12, 2025
 *      Author: khdan
 */


#include "logger.h"

static UART_HandleTypeDef *logger_uart = NULL;

void Logger_Init(UART_HandleTypeDef *huart) {
    logger_uart = huart;
}

void Logger_Print(const char *format, ...) {
    if (!logger_uart) return;

    char buffer[128];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    HAL_UART_Transmit(logger_uart, (uint8_t*)buffer, strlen(buffer), HAL_MAX_DELAY);
}

void Logger_Info(const char *format, ...) {
    if (!logger_uart) return;

    char buffer[128];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    char msg[160];
    snprintf(msg, sizeof(msg), "[INFO] %s\r\n", buffer);
    HAL_UART_Transmit(logger_uart, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
}

void Logger_Error(const char *format, ...) {
    if (!logger_uart) return;

    char buffer[128];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    char msg[160];
    snprintf(msg, sizeof(msg), "[ERROR] %s\r\n", buffer);
    HAL_UART_Transmit(logger_uart, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
}
