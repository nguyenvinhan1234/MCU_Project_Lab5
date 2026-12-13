/*
 * uart_communication_fsm.h
 *
 *  Created on: Nov 21, 2025
 *      Author: AnhThu
 */

#ifndef INC_UART_COMMUNICATION_FSM_H_
#define INC_UART_COMMUNICATION_FSM_H_

#include <stdint.h>

void uart_communication_fsm(void);
//void send_adc_packet(uint32_t value);
extern uint32_t ADC_value;

#endif /* INC_UART_COMMUNICATION_FSM_H_ */
