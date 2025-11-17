/*
 * timer.c
 *
 *  Created on: Nov 13, 2025
 *      Author: hi
 */

#include "timer.h"

int TIMER_CYCLE = 10;

int timer0_flag = 0;

int timer0_counter = 0;

void setTimer0(int duration){
	timer0_counter = duration / TIMER_CYCLE;
	timer0_flag = 0;
}

void timer_run(){
	if(timer0_counter > 0){
		timer0_counter--;
		if(timer0_counter <= 0) timer0_flag = 1;
	}
}
