# Report — Week 4 / Ex3

`student_id`: __2413062____    Commit của PREDICTION.md: ______

## 1. CPU% / stack HWM từng task
| Task | CPU% | Stack HWM (bytes còn trống) |
|---|---|---|
| sensor task | 21% | 488 |
| logger_task | 1% | 856 |
| measure_task | 1% | |
| process task | 2% | 488 |

Ảnh log UART đính kèm.
![measure](image/measure.png)
## 2. Cách tạo tải cao nhất
Mô tả task nhiễu / cơ chế ép worst-case đã dùng.
- Mô tả noise task: là task dùng busy-loop không có vTaskDelay, chạy vòng for 100000 lần rồi lặp lại ngay. Task này không bao giờ block nên luôn ở trạng thái Ready và chiếm hết thời gian CPU mà các task khác không dùng, đẩy IDLE task xuoings gần 0%.
## 3. Latency worst-case vs deadline
| | Dự đoán | Đo được | Đạt `ISR_TO_PROC_DEADLINE_US`? |
|---|---|---|---|
| Latency ISR→xử lý (worst-case) | 500us với tải giả 54.5us | 560.708us | không đạt `ISR_TO_PROC_DEADLINE_US` |

Ảnh logic analyzer đính kèm.
![latency](image/latency.png)
- Cạnh đầu kênh 0 là khi có ISR mỗi 2ms, cạnh đầu kênh 1 là bắt đầu process_task.
## 4. Phân tích (nếu không đạt)
Nguyên nhân cụ thể + đề xuất sửa (không bắt buộc phải sửa, chỉ cần phân
tích đúng).
- Nguyên nhân cụ thể là do thời gian đọc I2C trong sensor_task khá lâu (382.5us) nên sẽ làm latency lớn.
- Đề xuất: Khi nhận notify,
sensor_task gửi ngay mẫu đã đọc ở chu kỳ trước vào queue, rồi mới đọc I2C cho chu kỳ sau. Đồng thời đặt process_task priority 3 > sensor_task 2 để process_task preempt ngay sau khi mẫu vào queue, thay vì phải đợi sensor_task đọc I2C xong. Làm như vậy sẽ đẩy nhanh thời điểm process task nhưng lại làm mẫu được xử lý cũ hơn khoảng 1,5 ms.
## 5. Lệch so với dự đoán
Mỗi mục lệch + nguyên nhân.
| | Dự đoán | Đo được | Lệch |Nguyên nhân|
|---|---|---|---|---|
| Latency ISR→xử lý (worst-case) | 500us với tải giả 54.5us | 560.708us | 60.708us| Dự đoán chưa tính hết overhead: vào/thoát ISR, context switch qua PendSV, SysTick và các đoạn critical section làm trễ thêm|
| HWM sensor task | 130 byte | 488 byte| 358 byte| thực tế call depth nông và không gọi hàm nặng như printf/float|
| HWM process task | 160 | 488 |328 byte|Giống sensor task. Hai task cùng ra 488 cho thấy chúng có cùng kích thước stack và đường gọi hàm nông, nên mức dùng thực tế nhỏ và giống nhau|
| HWM logger task | 760 | 856 |96 byte|  Buffer định dạng chuỗi khai báo static/global hoặc truyền qua queue nên không nằm trên stack của task. Ngoài ra, ngắt chạy trên MSP, không tính vào stack của task |