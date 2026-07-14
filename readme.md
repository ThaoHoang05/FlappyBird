# HƯỚNG DẪN CÀI ĐẶT & CHẠY DỰ ÁN FLAPPY BIRD (STM32F429I-DISCO)

Dự án game **Flappy Bird** được phát triển trên nền tảng **TouchGFX (v4.26.1)** dành cho KIT vi điều khiển **STM32F429I Discovery (STM32F429I-DISCO / STM32F429I-DISC1)**. 

Trò chơi tích hợp màn hình TFT LCD hiển thị đồ họa mượt mà cùng các tính năng điều khiển phần cứng thực tế.

---

## 📌 Các Tính Năng Chính
- **Màn hình Start**: Hiển thị điểm số cao nhất (`bestScore`) được lưu trữ lại.
- **Màn hình Skin**: Lựa chọn màu sắc của chim (Chim đỏ - Red Skin hoặc Chim đen - Black Skin).
- **Màn hình Level**: Chọn độ khó (Easy - Python, Normal, Hard - Huster) ảnh hưởng đến tốc độ ống cống, kích thước khe hở và gia tốc rơi.
- **Màn hình Main (Gameplay)**:
  - Tích hợp điều khiển qua phần cứng: Nhấn nút **User Button (màu xanh dương)** trên KIT để điều khiển chim bay lên.
  - Phản hồi vật lý qua đèn **LED LD3** (chân `PG13` trên KIT):
    - Đèn chớp sáng nhanh (100ms) mỗi khi ghi điểm thành công.
    - Đèn nhấp nháy 3 lần liên tục khi Game Over.

---

## 🛠 Yêu cầu phần mềm
Để biên dịch và chạy dự án này, bạn cần cài đặt các công cụ sau:
1. **TouchGFX Designer (v4.26.1)**: Dùng để thiết kế giao diện, quản lý assets đồ họa và chạy giả lập trên PC.
2. **STM32CubeMX (v6.17.0 hoặc mới hơn)**: Dùng để quản lý và thay đổi cấu hình dự án/phần cứng nếu cần thiết.
3. **STM32CubeIDE (v1.15.0 hoặc mới hơn)**: Trình biên dịch C/C++ chính thức để build dự án và nạp code xuống KIT STM32.
4. **STM32CubeProgrammer**: Công cụ hỗ trợ nạp chương trình từ TouchGFX Designer xuống board.

---

## 💻 Hướng dẫn chạy giả lập trên máy tính (TouchGFX Simulator)
Bạn có thể thử nghiệm trò chơi ngay trên PC mà không cần kết nối phần cứng:

### Cách 1: Sử dụng TouchGFX Designer (Khuyến nghị)
1. Khởi động **TouchGFX Designer**.
2. Chọn **Open** -> tìm đến thư mục dự án và mở file `TouchGFX/MyApplication_3.touchgfx`.
3. Nhấp vào nút **Run Simulator** ở góc trên cùng bên phải (hoặc nhấn phím **F5**).
4. Sử dụng chuột nhấp vào màn hình giả lập để điều khiển chim bay lên.

### Cách 2: Sử dụng dòng lệnh (Command Line)
1. Mở **TouchGFX Environment** (thông qua lối tắt shortcut được tạo sẵn trên Desktop/Start menu sau khi cài TouchGFX).
2. Di chuyển (`cd`) đến thư mục `TouchGFX` của dự án.
3. Tiến hành build simulator:
   ```bash
   make -f simulator/gcc/Makefile -j8
   ```
4. Sau khi biên dịch thành công, khởi chạy file giả lập:
   ```bash
   build\bin\simulator.exe
   ```

---

## 🔌 Hướng dẫn nạp code xuống KIT STM32F429I Discovery

### 1. Chuẩn bị phần cứng
- Kết nối cổng **USB ST-LINK** trên KIT STM32F429I Discovery với máy tính bằng cáp USB Mini (hoặc cáp phù hợp tùy phiên bản board).
- Đảm bảo driver ST-LINK đã được cài đặt thành công (máy tính nhận diện được thiết bị trong Device Manager).

### 2. Nạp code trực tiếp từ TouchGFX Designer
1. Mở dự án trong **TouchGFX Designer**.
2. Đảm bảo kit STM32 đã được kết nối với PC.
3. Click nút **Run Target** ở góc trên bên phải (hoặc nhấn phím **F6**).
4. TouchGFX Designer sẽ tự động biên dịch ứng dụng và gọi STM32CubeProgrammer để nạp xuống board.

### 3. Nạp code và Debug bằng STM32CubeIDE
1. Khởi động **STM32CubeIDE**.
2. Chọn **File** -> **Import...** -> **General** -> **Existing Projects into Workspace**.
3. Tại mục **Select root directory**, click **Browse...** và chỉ đường dẫn tới thư mục gốc của dự án `d:\FlappyBird\MyApplication_3`.
4. Đảm bảo dự án `STM32F429I_DISCO_REV_D01` được chọn và nhấn **Finish**.
5. Nhấp chuột phải vào tên dự án trong tab *Project Explorer*, chọn **Build Project** để biên dịch toàn bộ mã nguồn.
6. Sau khi build thành công không có lỗi, nhấp chuột phải vào dự án -> chọn **Run As** (hoặc **Debug As**) -> **STM32 Cortex-M C/C++ Application**.
7. Chờ chương trình nạp xong, KIT sẽ tự động reset và chạy ứng dụng.

---

## 🎮 Cách chơi & Tương tác phần cứng
1. **Khởi đầu**: Tại màn hình **Start**, bấm vào nút `Next`.
2. **Chọn Skin & Độ khó**:
   - Chọn nhân vật chim màu Đỏ hoặc Đen bằng cách chọn các nút Radio, rồi bấm `Next`.
   - Chọn mức độ khó: **Easy** (Tốc độ trôi ống cực kỳ chậm, khoảng cách rộng), **Normal** (Tốc độ vừa phải), **Hard** (Tốc độ nhanh, ống hẹp, trọng lực rơi nhanh gấp đôi). Bấm `Next` để vào màn hình chính.
3. **Gameplay**:
   - **Trên Simulator (PC)**: Click chuột trái vào vùng màn hình game để chú chim nhảy lên.
   - **Trên KIT thực tế**: Nhấn nút **User Button (màu xanh dương)** trên KIT để điều khiển chim bay lên.
   - Tránh các chướng ngại vật di chuyển từ phải qua trái.
   - **Ghi điểm**: Khi vượt qua một chướng ngại vật thành công, điểm số tăng lên 1, đồng thời đèn **LED LD3** trên Kit sẽ chớp nhẹ.
   - **Thua cuộc**: Nếu chạm vào ống hoặc rơi xuống đất/lên trời, trò chơi sẽ kết thúc. Đèn **LED LD3** sẽ nhấp nháy liên tục 3 lần để báo hiệu Game Over.
   - Bấm nút **Replay** (hình mũi tên xoay tròn) để chơi lại vòng chơi hiện tại hoặc bấm nút **Home** (hình cánh cửa) để quay lại màn hình Start.