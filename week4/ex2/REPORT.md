# Report — Week 4 / Ex2

`student_id`: __2413062____    Commit của PREDICTION.md: ______

## 1. Mô tả lỗi non-FromISR đã sửa
Vị trí trong code, thông điệp/hành vi quan sát được trước khi sửa, và giải
thích chính xác vì sao đó là lỗi (tên macro assert nếu có, cơ chế kernel).
- Với bản thiết kế này sử dụng 1 task sensor riêng để đọc I2C, không dùng xQueueSendFromISR nên bỏ qua.
## 2. Kiến trúc hiện thực
So với design doc `week4/ex1/REPORT.md`: có điểm nào phải đổi so với thiết
kế ban đầu không? Vì sao?
- Kiến trúc giữ nguyên so với week4/ex1: Timer ISR (TIM2, 500 Hz) chỉ give notification cho
sensor_task (priority 3), sensor_task đọc I2C 400 kHz, gán timestamp t0
rồi gửi vào queue_raw (6 mẫu), process_task (priority 2) lọc rồi gửi vào queue_out (16 mẫu)
với timeout 0, logger_task (priority 1) gom 16 mẫu thành khối 256 B và gửi USART1. Không
có thay đổi về luồng, số task hay priority. 
## 3. Thông lượng UART
| Đại lượng | Dự đoán | Đo được |
|---|---|---|
| Khối/giây | 31.25 | 31.2 |
| Thời gian truyền 1 khối (us) | 22222.2| 22236.2 |

## 4. Lệch so với dự đoán
Mỗi mục lệch + nguyên nhân.
| Đại lượng | Dự đoán | Đo được| Lệch | Nguyên nhân|
|---|---|---|---|---|
| Khối/giây | 31.25 | 31.2 | 0.05 | Chỉ đếm được số khối nguyên trong cửa sổ đo nên kết quả bị làm tròn xuống|
| Thời gian truyền 1 khối (us) | 22222.2| 22236.2 |14us| Đo từ trước khi gọi HAL_UART_Transmit_IT đến sau ulTaskNotifyTake, nên cộng thêm thời gian HAL khởi động truyền và vào ISR lấy byte đầu, trễ ISR TxCplt, và thời gian chuyển ngữ cảnh đánh thức task.|
## 5. AI_LOG.md
Xác nhận file tồn tại và đầy đủ: __có____
