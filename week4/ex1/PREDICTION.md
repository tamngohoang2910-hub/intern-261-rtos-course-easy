# Dự đoán — Week 4 / Ex1

> **Commit TRƯỚC khi gửi design doc cho mentor duyệt.**

`student_id`: __2413062____

1. Với `SAMPLE_RATE_HZ` của bạn, chu kỳ lấy mẫu là bao nhiêu us? Dựa trên
   latency ISR→task thật bạn đã đo ở `week3/ex1`, dự đoán task xử lý có kịp
   `ISR_TO_PROC_DEADLINE_US` không? Trình bày phép tính, không đoán.
- Với `SAMPLE_RATE_HZ`=500Hz, chu kỳ lấy mẫu là 1/500s=2000us. Với latency ISR→task của mình là 13us khi có `portYIELD_FROM_ISR`. Ta có công thức: t_total = t_latency ISR→task + T_proc với:
+ t_latency ISR→task=13us
+ T_proc dự đoán là 50us. Do đó dự đoán task sẽ xử lý kịp `ISR_TO_PROC_DEADLINE_US`.
- Thời gian bắt đầu từ lúc mẫu đã nằm ở trong RAM (không tính thời gian I2C), thời gian đọc I2C do sensor task đọc bên ngoài chứ không đọc trong ISR để đảm bảo thời gian của ngắt không bị quá lâu, chỉ give notify.
2. Dự đoán tổng RAM (queue + stack mọi task) theo thiết kế của bạn, tính
   bằng bytes. So với `MAX_HEAP_BYTES`: còn dư bao nhiêu?
- `sample_t` = 16 byte (6 kênh int16_t của accel X,Y,Z và gyro X,Y,Z = 12 byte, cộng timestamp DWT 4 byte). Bộ đệm khối UART chứa LOG_BLOCK_SAMPLES = 16 mẫu => 16*16 = 256 byte. Task process, sensor task và idle task dùng 128 word cho stack, task uart_log dùng 256 word, mỗi task cần 96 byte cho TCB => tổng cho các task là (128*4+96)*3 + 256*4+96 = 1824 + 1120 = 2944 byte. Queue raw có 6 mẫu chiếm 6*16 = 96 byte và queue_out có 16 mẫu chiếm 16*16 = 256 byte và mỗi queue cần 80 byte cho header. Tổng cộng 256+2944+96+256+160 = 3712 byte => dư: 10240 - 3712 = 6528 byte.
3. Nếu task xử lý tạm thời chậm hơn ISR lấy mẫu (ví dụ do một task khác
   chiếm CPU), hàng đợi của bạn đầy sau bao nhiêu mẫu? Điều gì xảy ra với
   mẫu tiếp theo trong thiết kế của bạn?
- Nếu task xử lí tạm thời chậm hơn ISR lấy mẫu thì thời gian từ khi queue_raw trống đến khi ISR gửi mẫu thứ 7 sẽ bằng 6*2=12ms, mẫu thứ 7 trở đi sẽ bỏ. 
- Trong thiết kế của mình, khi task xử lý tạm thời chậm hơn ISR lấy mẫu thì sẽ được phát hiện bởi drop_raw.
4. Bạn dự đoán priority nào (ISR task xử lý vs. task ghi UART) sẽ cho kết
   quả đạt deadline tốt hơn? Vì sao?
- Dự đoán priority của proc_task nên cao hơn so với uart_log_task. Nguyên nhân là proc_task nằm trên đường xử lý dữ liệu có ràng buộc deadline cứng, do đó cần được scheduler ưu tiên cấp CPU ngay khi dữ liệu được đưa vào queue_raw. Ngược lại, uart_log_task thực hiện truyền dữ liệu theo khối LOG_BLOCK_SAMPLES nên có thể chấp nhận độ trễ lớn hơn.
