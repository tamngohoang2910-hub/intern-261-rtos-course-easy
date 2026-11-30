# Dự đoán — Week 4 / Ex3

> **Commit TRƯỚC khi đo tải cao nhất.**

`student_id`: __2413062____

1. Dự đoán CPU% của `logger_task` khi hệ thống ở tải cao nhất — ước lượng
   dựa trên `SAMPLE_RATE_HZ` và thời gian xử lý 1 mẫu bạn đã ước lượng ở
   `week4/ex1`.
- Khi hệ thống ở tải cao nhất là trạng thái chạy đầy đủ ở tốc độ lấy mẫu lớn nhất (500Hz). Do cách mình làm là sử dụng ngắt UART, khi gửi UART bằng HAL_UART_Transmit_IT rồi block chờ notification. Thời gian của `logger_task` là:
CPU_logger = SAMPLE_RATE_HZ * t_nhận_mẫu + (SAMPLE_RATE_HZ / LOG_BLOCK_SAMPLES) × t_mỗi_khối, với:
+ t_nhận_mẫu là nhận mẫu từ queue, tăng filled, dự đoán 3us.
+ t_mỗi_khối chỉ chạy khi đủ 16 mẫu, gọi HAL_UART_Transmit_IT, ulTaskNotifyTake, hai lần chuyển task, dự đoán khoảng 10us.
=> CPU_logger=500*3+(500/16)*10=1.813ms.
=>%CPU_logger = 1.813/1000=0.2%.   
2. Dự đoán stack HWM (bytes còn trống) của từng task — task nào bạn nghĩ
   sẽ có margin thấp nhất? Vì sao?
- Dự đoán:
+ sensor_task: HWM=130 B, stack thiết kế=128word=512 byte. Margin=25.4%
+ process_task: HWM=160 B, stack thiết kế=128word=512 byte. Margin=31.25%
+ logger_task: HWM=760 B, stack thiết kế=256word=1024 byte. Margin=74.22%
+ idle_task: HWM=420 B, stack thiết kế=128word=512 byte. Margin=82.03%
3. Dự đoán latency ISR→xử lý ở worst-case có còn nằm trong
   `ISR_TO_PROC_DEADLINE_US` không khi có task nhiễu priority cao hơn
   chạy cùng? Nếu không đạt, bạn dự đoán lệch bao nhiêu %?
- Với t_total = t_latency ISR→task + T_read + T_proc = 13+382.5+50=445.5us < `ISR_TO_PROC_DEADLINE_US`. Nếu có task nhiễu priority cao hơn chạy cùng có T_preemption >54.5us thì sẽ không đạt deadline. 