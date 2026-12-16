#include <stdint.h>
#include "interrupt.h"
#include "timer.h"
#include "uart.h"

extern void trap_entry(void);

#define MSTATUS_MIE (1UL << 3)
#define MIE_MTIE    (1UL << 7)

#define MCAUSE_INTERRUPT (1ULL << 63)
#define MCAUSE_CODE_MASK (~MCAUSE_INTERRUPT)
#define MACHINE_TIMER_CAUSE 7

void interrupt_init(void)
{
    uintptr_t trap_address = (uintptr_t)trap_entry;

    // Disable global interrupts during configuration
    asm volatile ("csrc mstatus, %0" : : "r"(MSTATUS_MIE) : "memory");

    // Set trap handler
    asm volatile ("csrw mtvec, %0" : : "r"(trap_address) : "memory");

    // Schedule first timer interrupt
    timer_schedule_next();

    // Enable machine timer interrupt
    asm volatile ("csrs mie, %0" : : "r"(MIE_MTIE) : "memory");

    // Enable global machine interrupts
    asm volatile ("csrs mstatus, %0" : : "r"(MSTATUS_MIE) : "memory");
}

void trap_handler(uint64_t mcause)
{
    uint64_t is_interrupt = mcause & MCAUSE_INTERRUPT;
    uint64_t cause_code = mcause & MCAUSE_CODE_MASK;

    if (is_interrupt && cause_code == MACHINE_TIMER_CAUSE)
    {
        timer_schedule_next();
        uart_puts("[TIMER] Interrupt occurred!\n");
    }
    else
    {
        uart_puts("[TRAP] Unexpected trap!\n");

        // Stop here instead of returning to the faulty instruction
        while (1)
        {
            asm volatile ("wfi");
        }
    }
}