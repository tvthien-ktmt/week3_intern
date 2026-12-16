# RISC-V Bare-metal Firmware – Intern B

## 1. Week 3 

Dự án xây dựng chương trình firmware Bare-metal bằng C và Assembly cho kiến trúc RISC-V, chạy trên môi trường mô phỏng QEMU `virt`.

Các chức năng chính:

- Khởi tạo môi trường chạy Bare-metal bằng Assembly.
- Thiết lập Stack Pointer và Global Pointer.
- Khởi tạo vùng dữ liệu BSS.
- Giao tiếp UART để xuất thông báo ra terminal.
- Cấu hình CLINT Timer.
- Xử lý Machine Timer Interrupt.
- Biên dịch chương trình thành file ELF để chạy trên QEMU.

## 2. Môi trường phát triển và kiểm thử

Môi trường đã sử dụng để biên dịch và chạy thử firmware:

| Thành phần | Phiên bản |
|---|---|
| Operating System | Ubuntu 22.04 |
| RISC-V GNU GCC | 10.2.0 |
| RISC-V Binutils / objdump | 2.35.1 |
| QEMU | 6.2.0 |
| GNU Make | 4.3 |
| GDB | GDB Multiarch 12.1 |
| Device Tree Compiler | DTC 1.6.1 |

Lưu ý:
- GDB được sử dụng thông qua lệnh `gdb-multiarch`.
- QEMU được sử dụng thông qua lệnh `qemu-system-riscv64`.
- Firmware đã được kiểm thử trực tiếp trên QEMU Ubuntu 22.04.

## 3. Cấu trúc thư mục

```text
Week3_Intern/
├── build/
│   └── firmware.elf
├── linker/
│   └── linker.ld
├── src/
│   ├── start.S
│   ├── trap.S
│   ├── main.c
│   ├── uart.c
│   ├── uart.h
│   ├── timer.c
│   ├── timer.h
│   ├── interrupt.c
│   └── interrupt.h
├── Makefile
├── roadmap.md
├── virt.dtb
└── virt.dts
```

## 4. Chức năng các thành phần

### start.S
- Là điểm bắt đầu chương trình `_start`.
- Khởi tạo thanh ghi GP và SP.
- Xóa vùng BSS.
- Gọi hàm `main()`.

### linker.ld
- Xác định địa chỉ bắt đầu RAM.
- Phân bố các section `.text`, `.rodata`, `.data`, `.sdata`, `.bss`.
- Xác định địa chỉ Stack.

### uart.c / uart.h
- Khởi tạo và giao tiếp UART.
- Xuất chuỗi ký tự ra terminal QEMU.

### timer.c / timer.h
- Truy cập CLINT Timer.
- Đọc bộ đếm thời gian `mtime`.
- Thiết lập thời điểm ngắt `mtimecmp`.
- Lên lịch ngắt tiếp theo.

### trap.S
- Là điểm tiếp nhận trap.
- Lưu và khôi phục các thanh ghi CPU.
- Đọc thanh ghi `mcause`.
- Gọi hàm xử lý trap bằng C.

### interrupt.c / interrupt.h
- Cấu hình thanh ghi `mtvec`, `mie`, `mstatus`.
- Xử lý Machine Timer Interrupt.
- Kiểm tra nguyên nhân gây trap.

### main.c
- Chạy chương trình chính.
- Xuất thông báo khởi động.
- Bật Timer Interrupt.
- Sử dụng `wfi` để chờ ngắt.

## 5. Cấu hình phần cứng QEMU virt

Firmware được xây dựng dựa trên cấu hình QEMU `virt`.

| Thành phần | Địa chỉ / thông số |
|---|---|
| RAM Base | `0x80000000` |
| RAM Size | 128 MB |
| RAM End | `0x88000000` |
| UART Base | `0x10000000` |
| UART Device | NS16550A |
| UART IRQ | 10 |
| CLINT Base | `0x02000000` |
| CLINT mtime | `0x0200BFF8` |
| CLINT mtimecmp (Hart 0) | `0x02004000` |
| Timebase Frequency | 10 MHz |
| Timer Interrupt | Machine Timer Interrupt, cause 7 |
| CPU ISA | RV64IMAC |
| ABI | LP64 |

Timer được cấu hình với chu kỳ 10.000.000 ticks, tương đương khoảng 1 giây tại timebase 10 MHz.

Lưu ý:
- Firmware hiện tại giả định chạy trên Hart 0.
- Firmware chạy trực tiếp ở Machine Mode.
- PLIC chưa được sử dụng trong chức năng Timer Interrupt hiện tại.
- Các địa chỉ và thông số trên được lấy từ Device Tree của QEMU `virt` đã kiểm tra trong môi trường phát triển.

## 6. Biên dịch chương trình

Tại thư mục gốc của dự án, chạy:

```bash
make clean
make
```

Sau khi biên dịch thành công, file ELF được tạo tại:

```text
build/firmware.elf
```

Kiểm tra file:

```bash
ls -lh build/firmware.elf
```

Kiểm tra ELF:

```bash
riscv64-unknown-elf-readelf -h build/firmware.elf
```

## 7. Chạy firmware trên QEMU

Chạy lệnh:

```bash
qemu-system-riscv64 \
    -machine virt \
    -bios none \
    -kernel build/firmware.elf \
    -m 128M \
    -nographic
```

Kết quả mong đợi:

```text
RISC-V Bare-metal started!
Timer interrupt enabled!
[TIMER] Interrupt occurred!
[TIMER] Interrupt occurred!
[TIMER] Interrupt occurred!
```

Thoát QEMU bằng tổ hợp phím:

```text
Ctrl + A
X
```

## 8. Kết quả kiểm thử

Firmware đã được biên dịch và chạy thử thành công trên QEMU 6.2.0, Ubuntu 22.04.

Các nội dung đã xác nhận:

- ELF64 RISC-V được tạo thành công.
- Entry point tại `0x80000000`.
- Hàm `_start` được liên kết đúng.
- Các hàm `main`, `trap_entry`, `trap_handler` được liên kết vào ELF.
- UART xuất thông báo thành công.
- Machine Timer Interrupt phát sinh định kỳ.
- Trap handler nhận và xử lý Timer Interrupt thành công.

## 9. Hướng dẫn tích hợp cho Intern A

Intern A sử dụng firmware `build/firmware.elf` để tích hợp và kiểm thử trên môi trường QEMU chung.

Cần đối chiếu các thông số sau:

1. QEMU machine: `virt`.
2. RAM: 128 MB, bắt đầu tại `0x80000000`.
3. Khởi chạy với `-bios none`.
4. UART: địa chỉ `0x10000000`.
5. CLINT: địa chỉ `0x02000000`.
6. Timebase: 10 MHz.
7. Chạy firmware ở Machine Mode, Hart 0.

Nếu môi trường QEMU của Intern A khác cấu hình trên, cần trao đổi để điều chỉnh firmware hoặc tham số chạy cho tương thích.

Lệnh chạy thử tham khảo:

```bash
qemu-system-riscv64 \
    -machine virt \
    -bios none \
    -kernel build/firmware.elf \
    -m 128M \
    -nographic
```



### Kết quả tích hợp từ Intern A

Intern A đã chạy firmware trên QEMU `virt` với CPU `rv64`, một hart, RAM 128 MB và `-bios none`. Ảnh dưới đây ghi lại UART khởi động thành công và các Machine Timer Interrupt phát sinh liên tục:

![Kết quả chạy firmware trên QEMU từ Intern A](docs/images/intern-a-qemu-result.png)
