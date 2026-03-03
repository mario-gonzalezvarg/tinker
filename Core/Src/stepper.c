/*
 * stepper.c
 *
 *  Created on: Feb 28, 2026
 *      Author: mars
 */

#include "stepper.h"

static uint32_t tim2_get_clk_hz(void) {
	RCC_ClkInitTypeDef clk;
	uint32_t flash;
	HAL_RCC_GetClockConfig(&clk, &flash);

	uint32_t pck1 = HAL_RCC_GetPCLK1Freq(); // PCLK1 has to be updated whenever its changed
	return (clk.APB1CLKDivider == RCC_HCLK_DIV1) ? pck1 : (2U * pck1);
}

void stepper_init(stepper_t *s, TIM_HandleTypeDef *htim, uint32_t channel,
		GPIO_TypeDef *dir_port, uint16_t dir_pin,
		GPIO_TypeDef *en_port, uint16_t en_pin) {

	s->htim = htim;
	s->channel = channel;
	s->dir_port = dir_port;
	s->dir_pin = dir_pin;
	s->en_port = en_port;
	s->en_pin = en_pin;
	s->step_rate = 100;
}

void stepper_enable(stepper_t *s, uint8_t enable) {
	HAL_GPIO_WritePin(s->en_port, s->en_pin, enable ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

void stepper_set_dir(stepper_t *s, uint8_t dir) {
	HAL_GPIO_WritePin(s->dir_port, s->dir_pin, dir ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

void stepper_set_step_rate(stepper_t *s, uint32_t steps_per_sec) {
	if (steps_per_sec == 0) steps_per_sec = 1;

	uint32_t tim_clk = tim2_get_clk_hz();

	// attempt to normalize clock to 1hz
	uint32_t presc_div = tim_clk / 1000000U;
	if (presc_div == 0) presc_div = 1;

	uint32_t psc = presc_div - 1U;
	uint32_t tick_hz = tim_clk / presc_div;

	uint32_t arr = (tick_hz / steps_per_sec);
	if (arr == 0) arr = 1;
	arr -= 1U;

	// stop timer while reconfiguring
	__HAL_TIM_DISABLE(s->htim);

	__HAL_TIM_SET_PRESCALER(s->htim, psc);
	__HAL_TIM_SET_AUTORELOAD(s->htim, arr);

	// 50% duty for STEP. 1 rising edge per period => 1 rising step per period
	__HAL_TIM_SET_COMPARE(s->htim, s->channel, (arr + 1U) / 2U);

	// force reload PSC/ARR into active registers
	__HAL_TIM_SET_COUNTER(s->htim, 0);
	__HAL_TIM_CLEAR_FLAG(s->htim, TIM_FLAG_UPDATE);
	__HAL_TIM_ENABLE(s->htim);
}

void stepper_start(stepper_t *s) {
	(void)HAL_TIM_PWM_Start(s->htim, s->channel);
}

void stepper_stop(stepper_t *s) {
	(void)HAL_TIM_PWM_Stop(s->htim, s->channel);
}


