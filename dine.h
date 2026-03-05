#ifndef _DINE_H_
#define _DINE_H_

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <limits.h>
#include <semaphore.h>

typedef enum state {
    CHANGING_TO_EATING,
    EATING,
    CHANGING_TO_THINKING,
    THINKING
} state_t;

typedef struct Phil {
    int id;
    char label; /*goes A, B, C, D, etc.*/

    /*each philosopher has two forks*/
    sem_t *left_fork;
    sem_t *right_fork;

    state_t state;

    int right_fork_held;
    int left_fork_held;
} Phil;

#ifndef NUM_PHILOSOPHERS
#define NUM_PHILOSOPHERS 5
#endif

#define THREAD_SHARED 0

void *philosopher_process(void *philosopher);
void parse_input(int argc, char *argv[]);
void populate_forks(void);
void populate_phils(void);
void status_and_state(Phil *phil, state_t state);
void status_and_fork(int *fork_held, int new_val);
void safe_sem_wait(sem_t *sem);
void safe_sem_post(sem_t *sem);
void pickup_forks(Phil *phil);
void putdown_forks(Phil *phil);

#endif