/*
 * fsm_command.h
 *
 *  Created on: Nov 13, 2025
 *      Author: hi
 */

#ifndef INC_FSM_COMMAND_H_
#define INC_FSM_COMMAND_H_

#include "global.h"

#define CMD_NONE 0  // No command
#define CMD_RST  1 	// RST
#define CMD_OK   2	// OK

#define STATE_IDLE		0  	// wait command !RST#
#define STATE_WAIT_OK	1	// wait command !OK#

void command_parser_fsm();

void uart_communiation_fsm(UART_HandleTypeDef *huart, ADC_HandleTypeDef *hadc);

#endif /* INC_FSM_COMMAND_H_ */
