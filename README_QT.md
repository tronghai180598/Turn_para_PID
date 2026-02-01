# Hướng dẫn build và chạy ứng dụng Qt Real-time PID Tuning

## Yêu cầu
- Qt 5.12 trở lên (hoặc Qt 6)
- Qt Charts module (thường có sẵn trong Qt)

## Build ứng dụng

### Cách 1: Sử dụng qmake
```bash
qmake flix_research.pro
make
```

### Cách 2: Sử dụng CMake (nếu muốn)
```bash
mkdir build
cd build
cmake ..
make
```

## Chạy ứng dụng
```bash
./flix_research_qt
```

## Tính năng
- **4 Slider** để điều chỉnh Kpf, Kp, Ki, Kd real-time
- **Setpoint input** để thay đổi giá trị đặt
- **Real-time plot** hiển thị Fi, Vi, Um
- **Start/Stop** button để bắt đầu/dừng simulation

## Sử dụng
1. Click **Start** để bắt đầu simulation
2. Kéo các slider để điều chỉnh hệ số PID
3. Thay đổi setpoint bằng spinbox
4. Quan sát đồ thị cập nhật real-time
5. Click **Stop** để dừng và reset

## Lưu ý
- Khi click Start, simulation sẽ reset về trạng thái ban đầu
- Các hệ số có thể thay đổi ngay cả khi simulation đang chạy
- Đồ thị tự động scale để hiển thị tất cả dữ liệu

