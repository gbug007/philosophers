#include "dine_print.h"


/*print bar (at beginning and end and 
between labels/status prints)*/
void print_bar() {
    int i, j;

    for (i = 0; i < NUM_PHILOSOPHERS; i++) {
        safe_putchar('|');

        for (j = 0; j < NUM_PHILOSOPHERS + 8; j++) {
            safe_putchar('=');
        }
    }

    if (printf("%s", "|\n") < 0) {
        perror("printf: bar");
        pthread_exit((void*) EXIT_FAILURE);
    }
}

/*print the labels for each semaphore*/
void print_labels() {
    int i, j;

    for (i = 0; i < NUM_PHILOSOPHERS; i++) {
        safe_putchar('|');

        /*blank space is NUM_PHILOSOPHERS + 1 in size*/
        for (j = 0; j < (NUM_PHILOSOPHERS + 1); j++) {
            safe_putchar(' ');
        }

        safe_putchar(phils[i].label);

        if (printf("      ") < 0) {
            perror("printf");
            exit(EXIT_FAILURE);
        }
    }

    if (printf("|\n") < 0) {
        perror("printf");
        exit(EXIT_FAILURE);
    }
}

/*print the status of every philosopher,
including held forks and state information*/
void print_statuses() {
    int i;
    
    for (i = 0; i < NUM_PHILOSOPHERS; i++) {
        print_status(phils + i);
    }

    /*print end of line*/
    if (printf("%s", "|\n") < 0) {
        perror("printf: end of line");
        pthread_exit((void*) EXIT_FAILURE);
    }
}

void print_status(Phil *phil) {
    /*try to print vertical bar at start*/
    if (printf("%s", "| ") < 0) {
        perror("printf: status bar start");
        pthread_exit((void*) EXIT_FAILURE);
    }

    /*prints which forks are picked up*/
    print_forks(phil); 
    print_state(phil);
}

void print_forks(Phil *phil) {
    int i;
    int fork_start = phil->id;
    int fork_end;

    if (phil->id == (NUM_PHILOSOPHERS - 1)) {
        /*last right fork is the first position*/
        fork_end = 0; 
    } else {
        /*otherwise it's the next position*/
        fork_end = fork_start + 1;
    }

    /*print which forks are available*/
    for (i = 0; i < NUM_PHILOSOPHERS; i++) {
        if ((i == fork_start) && (phil->left_fork_held == 1)) {
            /*if you're at the left fork and left fork is
            held down*/
            safe_putchar('0' + fork_start); /*char representation*/

        } else if ((i == fork_end) && (phil->right_fork_held == 1)) {
            /*if you're at the right fork and right fork is
            held down*/
            safe_putchar('0' + fork_end); /*char representation*/
            
        } else {
            safe_putchar('-'); /*dash otherwise*/
        }
    }
}

void print_state(Phil *phil) {
    char *state_str; /*string representing state*/
    /*get a string representation of the state*/
    state_str = state_tostr(phil->state);
        
    /*try to print left-aligned state*/
    if (printf(" %-6s", state_str) < 0) {
        perror("printf: state string");
        pthread_exit((void*) EXIT_FAILURE);
    }
}

/*putchar with error checking enabled*/
void safe_putchar(char c) {
    if (putchar(c) < 0) {
        perror("printchar");
        exit(EXIT_FAILURE);
    }
}

/*return the current state represented as a string*/
char *state_tostr(state_t state) {
    switch (state) {
        case EATING:
            return "Eat";
        case THINKING:
            return "Think";
        default:
            return "";
    }
}
