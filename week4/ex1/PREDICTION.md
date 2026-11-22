# Dự đoán — Week 4 / Ex1

> **Commit TRƯỚC khi gửi design doc cho mentor duyệt.**

`student_id`: __2413062____

1. Với `SAMPLE_RATE_HZ` của bạn, chu kỳ lấy mẫu là bao nhiêu us? Dựa trên
   latency ISR→task thật bạn đã đo ở `week3/ex1`, dự đoán task xử lý có kịp
   `ISR_TO_PROC_DEADLINE_US` không? Trình bày phép tính, không đoán.
- Với `SAMPLE_RATE_HZ`=500Hz, chu kỳ lấy mẫu là 1/500s=2000us. Với latency ISR→task của mình là 13us khi có `portYIELD_FROM_ISR`. Ta có công thức: t_total = t_latency ISR→task + t_I2C + T_proc với:
+ t_latency ISR→task=13us
+ t_I2C: là thời gian đọc raw accel/gyro của i2c. Vì để đọc 2 giá trị này thì cần đọc burst 14 byte (12 byte cho cả accel và gyro và 2 byte temp do nằm giữa 2 thanh ghi accel và gyro). Vì mỗi byte trên I2C sẽ tốn 9 xung clock tại chân SCL (gồm 8 bit kèm với ACK/NACK). Ngoài ra do đọc 3 giá trị thanh ghi nên sẽ cần 3 bit start và 1 bit stop, 1 bit ứng với 1 xung clock. Từ đó số xung clock =(3+14)*9 + bit start/stop= 9*17+4=157 clock. Vì I2C có tốc độ 400kHz => t_I2C = 157/400000 = 392.5 us. T_proc dự đoán là 50us. Do đó dự đoán task sẽ xử lý kịp `ISR_TO_PROC_DEADLINE_US`.
2. Dự đoán tổng RAM (queue + stack mọi task) theo thiết kế của bạn, tính
   bằng bytes. So với `MAX_HEAP_BYTES`: còn dư bao nhiêu?
- Ta có sample_t =16 byte (accel và gyro 3 kênh X,Y,Z kiểu int16_t(2 byte)), LOG_BLOCK_SAMPLES=16 mẫu => 2 buffer accel và gyro có thể chứa 16*16*2=512 byte. Theo dự đoán, task proc và idle task sẽ dùng 128 word cho stack, task uart_log dùng 256 word cho stack và mỗi task cần 96 byte cho TCB => tổng cộng cho các task (128*4+96)*2 +256*4+96 = 2336 byte. Queue raw có 6 mẫu nên chiếm 96 byte và queue_out có 16 mẫu chiếm 16*16=256 byte. Ngoài ra dành 100 byte cho overhead và header thì ta có tổng cộng 512+2336+96+256+100+16=3316 byte => dư : `MAX_HEAP_BYTES` - 3316 =6924 byte.
3. Nếu task xử lý tạm thời chậm hơn ISR lấy mẫu (ví dụ do một task khác
   chiếm CPU), hàng đợi của bạn đầy sau bao nhiêu mẫu? Điều gì xảy ra với
   mẫu tiếp theo trong thiết kế của bạn?
- Nếu task xử lí tạm thời châm hơn ISR lấy mẫu thì thời gian từ khi queue_raw trống đến khi ISR gửi mẫu thứ 7 sẽ bằng 6*2=12ms.
- Khi đó hàm xQueueSendFromISR() sẽ trả về errQUEUE_FULL, ISR bỏ qua mẫu mới và tăng biến drop. Các mẫu trong queue vẫn giữ nguyên.
4. Bạn dự đoán priority nào (ISR task xử lý vs. task ghi UART) sẽ cho kết
   quả đạt deadline tốt hơn? Vì sao?
- Dự đoán priority của proc_task nên cao hơn so với uart_log_task. Nguyên nhân là proc_task nằm trên đường xử lý dữ liệu có ràng buộc deadline cứng, do đó cần được scheduler ưu tiên cấp CPU ngay khi dữ liệu được đưa vào queue_raw. Ngược lại, uart_log_task thực hiện truyền dữ liệu theo khối LOG_BLOCK_SAMPLES nên có thể chấp nhận độ trễ lớn hơn.
