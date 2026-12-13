/*
 * command_parser_fsm.c
 *
 *  Created on: Nov 21, 2025
 *      Author: AnhThu
 */

#include "command_parser_fsm.h"
#include <string.h>

// command_flag: Cờ báo lệnh mới được phát hiện
uint8_t command_flag = 0;
// command_data: Lưu loại lệnh đã nhận
uint8_t command_data = CMD_NONE;

// Các trạng thái của FSM phân tích lệnh
typedef enum {
    WAIT_START,
    WAIT_END
} ParserState;

ParserState parser_state = WAIT_START; // FSM luôn bắt đầu bằng việc chờ lệnh

void command_parser_fsm(void) {
    // Nếu buffer rỗng, thoát ngay
    if (index_buffer == 0) return;

    // Lấy ký tự mới nhất vừa được thêm vào buffer
    uint8_t c = buffer[index_buffer - 1];

    switch (parser_state) {
        case WAIT_START: // 0: Đang chờ lệnh bắt đầu
            if (c == '!') {
                // Nếu nhận được '!', ta chuyển sang trạng thái chờ kết thúc
                parser_state = WAIT_END;
            }
            break;

        case WAIT_END: // 1: Đã nhận '!', đang chờ dữ liệu và ký tự kết thúc '#'
            if (c == '#') {
                // ĐÃ NHẬN KÝ TỰ KẾT THÚC, tiến hành kiểm tra lệnh

                // --- KIỂM TRA LỆNH !RST# (Độ dài 5 ký tự) ---
                // Điều kiện 1: Đủ 5 ký tự (index_buffer >= 5)
                // Điều kiện 2: Kiểm tra ngược từ đầu buffer đến cuối
                if (index_buffer >= 5 &&
                    buffer[index_buffer-5] == '!' &&
                    buffer[index_buffer-4] == 'R' &&
                    buffer[index_buffer-3] == 'S' &&
                    buffer[index_buffer-2] == 'T') {

                        command_flag = 1;     // Bật cờ báo có lệnh mới
                        command_data = CMD_RST; // Xác định lệnh là RST
                }

                // --- KIỂM TRA LỆNH !OK# (Độ dài 4 ký tự) ---
                else if (index_buffer >= 4 &&
                    buffer[index_buffer-4] == '!' &&
                    buffer[index_buffer-3] == 'O' &&
                    buffer[index_buffer-2] == 'K') {

                        command_flag = 1;     // Bật cờ báo có lệnh mới
                        command_data = CMD_OK;  // Xác định lệnh là OK
                }

                index_buffer = 0;       // Reset index_buffer để xóa sạch buffer cho lần nhận lệnh tiếp theo
                parser_state = WAIT_START; // Quay về trạng thái chờ lệnh mới
            }
            break;
    }
}
