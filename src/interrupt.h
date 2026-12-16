#ifndef INTERRUPT_H
#define INTERRUPT_H

#include <stdint.h>

void interrupt_init(void);
void trap_handler(uint64_t mcause);

#endif