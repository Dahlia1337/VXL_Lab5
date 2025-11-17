/*
 * global.c
 *
 *  Created on: Nov 13, 2025
 *      Author: hi
 */
#include "global.h"
#include "fsm.h"

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;

int command_flag = CMD_NONE;
