/*
 * stepper.h
 *
 *  Created on: Feb 28, 2026
 *      Author: mars
 */
#pragma once
#include "stm32g4xx_hal.h"
#include <stdint.h>

#ifndef INC_STEPPER_H_
#define INC_STEPPER_H_


typedef struct {
	TIM_HandleTypeDef *htim;
	uint32_t channel;

	GPIO_TypeDef *dir_port;
	uint16_t dir_pin;

	GPIO_TypeDef *en_port;
	uint16_t en_pin;

	uint32_t step_rate;

}stepper_t;

void stepper_init(stepper_t *s, TIM_HandleTypeDef *htim, uint32_t channel,
		GPIO_TypeDef *dir_port, uint16_t dir_pin, GPIO_TypeDef *en_port, uint16_t en_pin);


// 1 = enable, 0 = disable driver
void stepper_enable(stepper_t *s, uint8_t enable);
//0 or 1
void stepper_set_dir(stepper_t *s, uint8_t dir);
void stepper_set_step_rate(stepper_t *s, uint32_t steps_per_sec);
void stepper_start(stepper_t *s);
void stepper_stop(stepper_t *s);

#endif /* INC_STEPPER_H_ */
