# Dự đoán — Week 4 / Ex2

> **Commit TRƯỚC khi nạp chương trình.**

`student_id`: __2413062____

1. Lỗi gọi API queue không phải `FromISR` bên trong ISR sẽ gây ra hiện
   tượng gì khi chạy (configASSERT? treo? reset?). Giải thích bằng cơ chế
   (ngăn xếp ISR, gọi `vTaskSuspendAll`/scheduler từ ngữ cảnh ngắt), không
   chỉ "nó bị lỗi".
- Với các API queue này sẽ gọi vTaskSuspendAll() để bảo vệ cấu trúc dữ liệu trong quá trình thao tác. Nhưng trong ISR không được phép suspend/resume scheduler nên khi có cấu hình configASSERT thì hệ thống sẽ phát hiện lỗi này và dừng chương trình ngay tại vị trí assertion. Ngoài ra, trong trường hợp không có configASSERT thì hệ thống sẽ không có cơ chế phát hiện ra lỗi, trong các API queue này có thể gọi taskENTER_CRITICAL(), các ISR có độ ưu tiên thấp hơn hoặc bằng ngưỡng bị che từ đó sẽ làm ISR bị trì hoãn dẫn đến nguy cơ mất sự kiện.
- Ngoài ra, ISR sử dụng ngăn xếp (stack) riêng của ngữ cảnh ngắt, trong khi scheduler quản lý việc chuyển đổi giữa các task. Gọi API không phù hợp có thể làm sai lệch trạng thái hệ thống. 
2. Sau khi sửa đúng API `FromISR`, dự đoán số mẫu ghi UART mỗi giây =
   `SAMPLE_RATE_HZ` / `LOG_BLOCK_SAMPLES` khối/giây. Tính ra con số.
- Với SAMPLE_RATE_HZ = 500, LOG_BLOCK_SAMPLES = 16, ta có:
+ 500/16=31.25 khối/giây. Do 1 khối 16*16=256 byte nên 1 giây sẽ truyền được 256*31.25=8000 byte. UART sử dụng 115200 baud nên truyền được 115200byte/s có thể chạy được.
3. Với `UART_BAUD` của bạn, một khối `LOG_BLOCK_SAMPLES` mẫu mất bao lâu để
   truyền xong? Có nguy cơ UART chưa gửi xong khối cũ mà khối mới đã sẵn
   sàng không?
- Với `UART_BAUD` của mình là 115200, một khối `LOG_BLOCK_SAMPLES` sẽ mất:
+ UART 8N1 mỗi byte gồm 10bit, mà khối `LOG_BLOCK_SAMPLES` có 256 byte nên tổng cộng là 2560 byte/`UART_BAUD`=22.22ms.
+ Chu kì tạo 1 khối: 16 mẫu*2ms=32ms.
- Vì 22.22ms<32ms nên UART gửi xong trước khi khối kế tiếp đầy.
