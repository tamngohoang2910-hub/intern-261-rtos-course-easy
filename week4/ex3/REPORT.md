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
- Cạnh đầu kênh 1 là khi có ISR mỗi 2ms, cạnh đầu kênh 2 là bắt đầu process_task.
## 4. Phân tích (nếu không đạt)
Nguyên nhân cụ thể + đề xuất sửa (không bắt buộc phải sửa, chỉ cần phân
tích đúng).

## 5. Lệch so với dự đoán
Mỗi mục lệch + nguyên nhân.
