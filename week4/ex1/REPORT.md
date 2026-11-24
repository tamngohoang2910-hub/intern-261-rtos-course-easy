# Report — Week 4 / Ex1 (Design doc)

`student_id`: __2413062____    Commit của PREDICTION.md: ______

> File này ĐÓNG VAI TRÒ design doc 2–3 trang nộp cho mentor duyệt trước khi
> viết code. Điền đủ số liệu — không mô tả chung chung.

## 1. Task diagram
Mô tả (sơ đồ ASCII hoặc ảnh chèn vào) luồng: ISR lấy mẫu MPU6050 → hàng đợi
→ task xử lý → task ghi UART. Ghi rõ priority từng task.
![so_do](image/sodo.png)
## 2. Timing budget
| Đại lượng | Công thức / nguồn số liệu | Giá trị |
|---|---|---|
| Chu kỳ lấy mẫu | 1 / `SAMPLE_RATE_HZ`=1/500 |2000us |
| Latency ISR→task (đo thật, week3/ex1) | [w3/ex1](../../week3/ex1/REPORT.md)  | 13us |
| Thời gian xử lý 1 mẫu (ước lượng) | [prediction](../../week4/ex1/PREDICTION.md) | 50us |
| Tổng so với `ISR_TO_PROC_DEADLINE_US`=500us | t_total = t_latency ISR→task + T_proc = 13+50=63us <500us. Deadline ở đây tính bằng t2-t0 với t0= lúc mẫu đã nằm trong RAM (sau khi sensor_task đọc I2C xong,
ghi timestamp DWT, ngay trước xQueueSend vào queue_raw), t2 = lúc process_task gửi xong vào
queue_out| Đạt |

## 3. RAM budget
| Thành phần | Kích thước | Ghi chú |
|---|---|---|
| Queue (độ dài × cỡ phần tử) | (6+16)*16 +80*2=512 | queue_raw (6 slot) và queue_out (16 slot), mỗi slot 16 byte|
| Stack task lấy mẫu |  128 word = 512 byte |  |
| Stack task xử lý | 128 word  = 512 byte | |
| Stack task ghi UART | 256 word= 1024 byte | |
| Stack task idle | 128 word  = 512 byte | |
| Bộ đệm UART | 16*16=256 byte | là số mẫu mỗi khối ghi ra UART |
| Overhead | 96*4 | là TCB và header của 4 task đã căn lề heap_4 |
| **Tổng** | 3712 | nhỏ hơn LOG_BLOCK_SAMPLES nên đạt|

## 4. Lựa chọn API đồng bộ
Queue / event group / stream buffer — vì sao chọn cái này cho pipeline này.
- Nên chọn queue cho pipeline này vì một số lí do sau:
+ Với event group: cách này không chứa các mẫu nên phải lưu mẫu ở 1 nơi khác. Ngoài ra khi ISR set bit 2 lần nhưng task đọc chưa kịp thì sẽ làm mất mẫu mà không hề biết. 
+ Với stream buffer: cách này khi buffer sắp đầy thì nhận bao nhiêu byte sẽ ghi bấy nhiêu, từ đó làm lệch các giá trị gửi phía sau sẽ gây sai kết quả đọc.
+ Với queue: nên dùng cách này do có thể lưu các mẫu và mỗi mẫu trong queue sẽ có kích thước cố định là 16 byte.
## 5. Xử lý khi hàng đợi đầy
Drop mẫu mới hay mẫu cũ? Có đếm số mẫu bị rớt để báo cáo ở ex3 không?
- Drop mẫu mới, với queue_raw, khi đầy thì sẽ bỏ mẫu mới đó và tăng drop_raw. Còn với queue_out sau khi đầy thì process_task sẽ bỏ mẫu vừa xử lí xong và tăng drop_proc.
- Có đếm số mẫu bị drop (queue_raw là đầy thì tăng drop_raw, proc_task đầy thì tăng drop_proc).
## 6. Mentor duyệt
Chữ ký / ghi chú của mentor sau buổi duyệt thiết kế: ______
