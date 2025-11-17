/*
 * fsm_command.c
 *
 *  Created on: Nov 13, 2025
 *      Author: hi
 */

#include "fsm.h"

static int uart_state = 0;
static uint32_t adc_value = 0;
int first = 1;
char tx_buffer[20];

void command_parser_fsm()
{
    if (index_buffer >= 5 &&
        buffer[index_buffer - 5] == '!' &&
        buffer[index_buffer - 4] == 'R' &&
        buffer[index_buffer - 3] == 'S' &&
        buffer[index_buffer - 2] == 'T' &&
        buffer[index_buffer - 1] == '#')
    {
        command_flag = CMD_RST;
        HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_RESET);
        index_buffer = 0;
    }

    else if (index_buffer >= 4 &&
             buffer[index_buffer - 4] == '!' &&
             buffer[index_buffer - 3] == 'O' &&
             buffer[index_buffer - 2] == 'K' &&
             buffer[index_buffer - 1] == '#')
    {
        command_flag = CMD_OK;
        HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_SET);
        index_buffer = 0;
    }
};

void uart_communiation_fsm(UART_HandleTypeDef *huart, ADC_HandleTypeDef *hadc){
	switch (uart_state){
		case STATE_IDLE:
			if (command_flag == CMD_RST){
				command_flag = CMD_NONE;

				adc_value = HAL_ADC_GetValue(hadc);

				sprintf(tx_buffer, " !ADC=%ld# ", adc_value);
				HAL_UART_Transmit(huart, (uint8_t*)tx_buffer, strlen(tx_buffer), 1000);

				first = 1;
				uart_state = STATE_WAIT_OK;
			}
			break;
		case STATE_WAIT_OK:
			if (first == 1) {
				setTimer0(3000);
				first = 0;
			}

			if (command_flag == CMD_OK){
				command_flag = CMD_NONE;
				uart_state = STATE_IDLE;
				first = 1;
			}
			else if (command_flag == CMD_RST){
				uart_state = STATE_IDLE;
				first = 1;
			}
			else if (timer0_flag == 1){
				setTimer0(3000);
				HAL_UART_Transmit(huart, (uint8_t*)tx_buffer, strlen(tx_buffer), 1000);
			}
			break;
		default: uart_state = STATE_IDLE; break;
	}
}
