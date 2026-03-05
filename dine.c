#include "dine.h"
#include "dine_print.h"
#include "dawdle.h"

sem_t forks[NUM_PHILOSOPHERS];
Phil phils[NUM_PHILOSOPHERS];
sem_t mutex;
int cycle_count;

/*loops around one of four states
CHANGING_TO_EATING - currently picking up forks
EATING - has two forks, hangs around this state
CHANGING_TO_THINKING - putting forks down
THINKING - has no forks, hangs around this state*/
void *philosopher_process(void *philosopher) {
    Phil *phil = (Phil *) philosopher;
    int cur_cycle = 0;

    while (cur_cycle < cycle_count) {
        switch (phil->state) {
            case CHANGING_TO_EATING:
                /*pick up both forks 
                then change state to eating*/
                pickup_forks(phil);
                status_and_state(phil, EATING);
                break;

            case EATING:
                /*dawdle then go to transition state*/
                dawdle();
                status_and_state(phil, CHANGING_TO_THINKING);
                break;

            case CHANGING_TO_THINKING:
                /*put down both forks
                then change state to thinking*/
                putdown_forks(phil);
                status_and_state(phil, THINKING);
                break;

            case THINKING:
                /*dawdle then go to transition state
                and increment current cycle*/
                cur_cycle++;
                dawdle();
                status_and_state(phil, CHANGING_TO_EATING);
                break;
        }
    }

    return NULL;
}

/*switch which fork you start with (right or left) to 
prevent deadlocking philosophers*/
void pickup_forks(Phil *phil) {
    if (phil->id % 2) { /*odd philosopher*/
        /*pick up left fork then right*/
        safe_sem_wait(phil->left_fork);
        status_and_fork(&(phil->left_fork_held), 1);

        safe_sem_wait(phil->right_fork);
        status_and_fork(&(phil->right_fork_held), 1);
        
    } else { /*even philosopher*/
        /*pick up right fork then left*/
        safe_sem_wait(phil->right_fork);
        status_and_fork(&(phil->right_fork_held), 1);

        safe_sem_wait(phil->left_fork);
        status_and_fork(&(phil->left_fork_held), 1);
    }
}

void putdown_forks(Phil *phil) {
    /*put down right fork then left fork
    is there a problem with the ordering? 
    (printing update then changing flag, then posting)*/
    status_and_fork(&(phil->right_fork_held), 0);
    safe_sem_post(phil->right_fork);

    status_and_fork(&(phil->left_fork_held), 0);
    safe_sem_post(phil->left_fork);
    
}

/*block, print, then unblock*/
void status_and_state(Phil *phil, state_t state) {
    safe_sem_wait(&mutex);
    phil->state = state;
    print_statuses();
    safe_sem_post(&mutex);
}

/*block, print, then unblock*/
void status_and_fork(int *fork_held, int new_val) {
    safe_sem_wait(&mutex);
    *fork_held = new_val;
    print_statuses();
    safe_sem_post(&mutex);
}

/*wait for a semaphore safely*/
void safe_sem_wait(sem_t *sem) {
    if (sem_wait(sem) < 0) {
        perror("sem_wait");
        pthread_exit((void *) EXIT_FAILURE);
    }
}

/*post a semaphore safely*/
void safe_sem_post(sem_t *sem) {
    if (sem_post(sem) < 0) {
        perror("sem_post");
        pthread_exit((void *) EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    int i; /*index*/
    pthread_t threads[NUM_PHILOSOPHERS]; /*thread IDs*/
    int num_phil = NUM_PHILOSOPHERS;

    parse_input(argc, argv);

    populate_forks();
    populate_phils();

    print_bar();
    print_labels();
    print_bar();

    if (sem_init(&mutex, THREAD_SHARED, 1) < 0) {
        perror("sem_init: mutex");
        exit(EXIT_FAILURE);
    }

    status_and_state(phils, CHANGING_TO_EATING);

    /*create all the threads*/
    for (i = 0; i < num_phil; i++) {
        int response;

        response = pthread_create(
            &threads[i], /*pass to child threads*/
            NULL, /*default attributes*/
            philosopher_process,
            (void *) (phils + i)
        );

        if (response != 0) {
            /*there was an error*/
            fprintf(
                stderr, "Philosopher #%d: %s\n", 
                i, strerror(response)); 
            exit(EXIT_FAILURE);
        }
    }

    for (i = 0; i < NUM_PHILOSOPHERS; i++) {
        if (pthread_join(threads[i], NULL)) {
            perror("pthread_join");
            exit(EXIT_FAILURE);
        }
    }

    print_bar();

    /*made it through!*/
    return 0;

}

void parse_input(int argc, char *argv[]) {
    if (argc > 2) {
        /*user gave too many arguments*/
        perror("too many args");
        exit(EXIT_FAILURE);

    } else if (argc == 2) {
        /*cycle count given from argument*/
        cycle_count = strtol(argv[1], NULL, 10);

        /*if underflow or overflow error occurred*/
        if (cycle_count == LONG_MIN || cycle_count == LONG_MAX) {
            perror("strtol");
            exit(EXIT_FAILURE);
        }

        cycle_count = (int) cycle_count;

        if (cycle_count == INT_MIN || cycle_count == INT_MAX) {
            perror("cycle_count: too large for int");
            exit(EXIT_FAILURE);
        }

        /*error-handle bad input*/
        if (cycle_count < 1) {
            perror("can only take positive values");
            exit(EXIT_FAILURE);
        }

    } else {
        /*cycle count defaults to 1*/
        cycle_count = 1;
    }
}

/*populate the forks array with values*/
void populate_forks() {
    int i;

    for (i = 0; i < NUM_PHILOSOPHERS; i++) {
        /*populate the forks array*/
        if (sem_init(forks + i, THREAD_SHARED, 1) < 0) {
            fprintf(stderr, "sem_init: fork %d", i);
            exit(EXIT_FAILURE);
        }
    }
}

void populate_phils() {
    int i;
    int num_phil = NUM_PHILOSOPHERS;

    /*assign basic struct info*/
    for (i = 0; i < num_phil; i++) {
        phils[i].id = i;
        phils[i].label = 'A' + i;
        phils[i].state = CHANGING_TO_EATING;
        /*start with all forks put down*/
        phils[i].left_fork_held = 0;
        phils[i].right_fork_held = 0;
    }

    /*assign all fork values*/
    for (i = 0; i < (num_phil - 1); i++) {
        phils[i].left_fork = forks + i;
        phils[i].right_fork = forks + i + 1;
    }

    phils[num_phil - 1].left_fork = forks + (num_phil - 1);
    phils[num_phil - 1].right_fork = forks;
}