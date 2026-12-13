/*
 * uart_communication_fsm.c
 *
 *  Created on: Nov 21, 2025
 *      Author: AnhThu
 */

#include "uart_communication_fsm.h"
#include "command_parser_fsm.h"
#include "main.h"
#include <string.h>
#include <stdio.h>

extern UART_HandleTypeDef huart2;
extern ADC_HandleTypeDef hadc1;

// Biến lưu trữ giá trị ADC
uint32_t ADC_value = 0;

typedef enum {
    COMM_IDLE,    // Trạng thái chờ lệnh !RST#
    COMM_WAIT_OK  // Trạng thái chờ xác nhận !OK#
} CommState;

CommState comm_state = COMM_IDLE; // Bắt đầu ở trạng thái chờ lệnh !RST#

// Biến lưu thời điểm gửi gói tin (dùng để kiểm tra timeout 3 giây)
uint32_t timer_wait_ok = 0;
// Buffer tạm dùng để định dạng và chứa dữ liệu gửi đi
char tx_str[100];

void uart_communication_fsm(void) {
    switch (comm_state) {
    case COMM_IDLE:
        // Trạng thái chờ lệnh !RST#
        if (command_flag == 1 && command_data == CMD_RST) {
            // Đã nhận được !RST#
            ADC_value = HAL_ADC_GetValue(&hadc1); // Đọc giá trị ADC

            // Gửi gói tin dữ liệu chính thức
            sprintf(tx_str, "!ADC=%lu#\r\n", ADC_value);
            HAL_UART_Transmit(&huart2, (uint8_t*)tx_str, strlen(tx_str), 1000);

            timer_wait_ok = HAL_GetTick(); // Ghi nhận thời điểm bắt đầu chờ
            comm_state = COMM_WAIT_OK;    // Chuyển sang trạng thái chờ xác nhận
            command_flag = 0;             // Xóa cờ RST để tránh xử lý lại
        }
        break;

    case COMM_WAIT_OK:
        // Trạng thái chờ xác nhận !OK#

        // KIỂM TRA 1: Xử lý xác nhận thành công
        if (command_flag == 1 && command_data == CMD_OK) {
        	sprintf(tx_str, " [SUCCESS]COMMUNICATION COMPLETE.\r\n");
			HAL_UART_Transmit(&huart2, (uint8_t*)tx_str, strlen(tx_str), 1000);
            comm_state = COMM_IDLE;       // Quay về trạng thái chờ lệnh
            command_flag = 0;             // Xóa cờ OK
        }
        // KIỂM TRA 2: Xử lý Timeout (3 giây)
        else if (HAL_GetTick() - timer_wait_ok >= 3000) {

            // Gửi thông báo Timeout
            sprintf(tx_str, "[TIMEOUT] The value is kept as the previous.\r\n");
            HAL_UART_Transmit(&huart2, (uint8_t*)tx_str, strlen(tx_str), 1000);
            // Gửi lại gói tin dữ liệu ADC cũ
            sprintf(tx_str, "!ADC=%lu#\r\n", ADC_value);
            HAL_UART_Transmit(&huart2, (uint8_t*)tx_str, strlen(tx_str), 1000);

            timer_wait_ok = HAL_GetTick(); // Reset lại bộ đếm timer để chờ 3s tiếp theo
        }
        break;
    }
}
