
#include "uart.h"
#include "interrupt.h"

int main(void)
{
    uart_puts("RISC-V Bare-metal started!\n");

    // Initialize machine timer interrupt
    interrupt_init();

    uart_puts("Timer interrupt enabled!\n");

    while (1)
    {
        // Wait for interrupt
        asm volatile ("wfi");
    }

    return 0;
}
