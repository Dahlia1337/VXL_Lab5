/*
 * global.h
 *
 *  Created on: Nov 13, 2025
 *      Author: hi
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "fsm.h"
#include "timer.h"
#include <string.h>
#include <stdio.h>


#define MAX_BUFFER_SIZE 100

extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer;
extern uint8_t buffer_flag;

extern int command_flag;



#endif /* INC_GLOBAL_H_ */
