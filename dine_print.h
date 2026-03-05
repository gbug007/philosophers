#ifndef _DINE_PRINT_H_
#define _DINE_PRINT_H_

#include "dine.h"

extern Phil phils[NUM_PHILOSOPHERS];

void print_bar(void);
void print_labels(void);
void print_statuses(void);
void print_status(Phil *phil);
void print_forks(Phil *cur_phil);
void print_state(Phil *phil);
void safe_putchar(char c);
char *state_tostr(state_t state);

#endif