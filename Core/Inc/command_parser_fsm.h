/*
 * command_parser_fsm.h
 *
 *  Created on: Nov 21, 2025
 *      Author: AnhThu
 */

#ifndef INC_COMMAND_PARSER_FSM_H_
#define INC_COMMAND_PARSER_FSM_H_

#include <stdint.h>

extern uint8_t buffer[];
extern uint8_t buffer_flag;
extern uint8_t index_buffer;

extern uint8_t command_flag;
extern uint8_t command_data;

#define CMD_NONE  0
#define CMD_RST   1
#define CMD_OK    2

void command_parser_fsm(void);

#endif /* INC_COMMAND_PARSER_FSM_H_ */
