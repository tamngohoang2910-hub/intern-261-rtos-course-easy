# AI_LOG.md — Week 4 / Ex2

> Bắt buộc: ghi lại MỌI prompt đã dùng với AI khi làm bài này. Thiếu file
> này hoặc không tự giải thích được code mình nộp khi vấn đáp = phần vấn
> đáp của bài = 0 (xem SYLLABUS.md "Điểm liệt").

| # | Prompt (tóm tắt) | AI dùng | Mình giữ lại gì / sửa gì |
|---|---|---|---|
|1 |Hỏi cách viết `sampler_isr.c` theo hướng Timer ISR give notification cho sensor_task đọc I2C | Claude| Giữ cấu trúc: ISR chỉ `vTaskNotifyGiveFromISR` + `portYIELD_FROM_ISR`, `sensor_task` đọc I2C rồi `xQueueSend`, `ulTaskNotifyTake` đếm `missed_ticks`. Bỏ phần AI viết cấu hình thanh ghi TIM2, vì mình cấu hình TIM2 bằng CubeMX  |
| 2 | Hỏi cách điền `mpu6050.c` (TODO 1, TODO 2) | Claude | Giữ cách ghép byte big-endian cho 6 kênh, bỏ 2 byte nhiệt độ.|
|3 | Hỏi script Python đọc cổng COM, giải mã khối nhị phân 256 B | Claude | Giữ: căn byte bằng cách tìm offset mà `timestamp` tăng đều ~144000, đếm `dropped`. |
| 4 | Nhờ kiểm tra `app_main.c` | Claude | AI chỉ ra: biến `process_task`/`logger_task` trùng tên hàm, `configASSERT` kiểm tra nhầm đối tượng, tạo `process_task` hai lần. Mình sửa thành một biến `ok`, bỏ tạo trùng, dùng stack/priority đúng design doc. |
| 5 | Hỏi vì sao build lỗi `hi2c1 undeclared` | Claude | Mình bật I2C1 trong CubeMX, generate lại, thêm `extern I2C_HandleTypeDef hi2c1;` vào `mpu6050.c`. |
| 6 | Hỏi cách viết `logger_task.c` (gom 16 mẫu, gửi UART) | Claude | Giữ: mảng `block[]`, `HAL_UART_Transmit_IT` + notification báo gửi xong, `queue_out_hwm`. Sửa: tên queue thành `queue_out`, bỏ `vTaskDelay(1)` của template. |
