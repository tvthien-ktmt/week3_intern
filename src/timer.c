
#include "timer.h"

#define CLINT_BASE  0x02000000UL

#define CLINT_MTIME \
    (*(volatile uint64_t *)(CLINT_BASE + 0xBFF8))

#define CLINT_MTIMECMP \
    (*(volatile uint64_t *)(CLINT_BASE + 0x4000))

// Read the current timer counter
uint64_t timer_get_time(void)
{
    return CLINT_MTIME;
}

// Set the next timer interrupt time
void timer_set_compare(uint64_t value)
{
    CLINT_MTIMECMP = value;
}

// Schedule the next interrupt
void timer_schedule_next(void)
{
    timer_set_compare(timer_get_time() + TIMER_INTERVAL);
}
