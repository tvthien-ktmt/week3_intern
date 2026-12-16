
#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

#define TIMER_INTERVAL 10000000ULL

uint64_t timer_get_time(void);
void timer_set_compare(uint64_t value);
void timer_schedule_next(void);

#endif
