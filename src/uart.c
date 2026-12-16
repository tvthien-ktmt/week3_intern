#include "uart.h"

#define UART_BASE  0x10000000UL // địa chỉ cơ sở UART trên QEMU virt.

#define UART_THR   (*(volatile unsigned char *)(UART_BASE + 0)) //thanh ghi truyền dữ liệu, ghi một ký tự vào đây để gửi đi.
#define UART_LSR   (*(volatile unsigned char *)(UART_BASE + 5)) // Đọc hoặc truy cập vào thanh ghi trạng thái UART (LSR) tại địa chỉ UART_BASE + 5

#define UART_LSR_THRE (1 << 5) //bit 5 báo thanh ghi truyền đang trống.
//UART_LSR la thanh ghi trong trinh mo phong QEMU nhe

// Bit so 5 la THRE la bit du lieu nhe neu o muc 1 thif co the truyen duw lieu con 0 la chua the 

void uart_putc(char c)
{
    while ((UART_LSR & UART_LSR_THRE) == 0)
    {
        // Doiwj thanh ghi so 5 cua UART_LSR vaf UART_LSR_THRE o muc 1 thi gui du lieu nhe
        // Neu bang 0 thi tiep tucj cho nhe 
    
    }

    UART_THR = c;
}

void uart_puts(const char *str)
{
    while (*str)
    {
        uart_putc(*str);
        str++;
    }
}
