#ifndef PHILOSOPHERS_H
#define PHILOSOPHERS_H

#include <stddef.h>   /* NULL, used by the strategy files */

#define N 5

/* Fork i sits between philosopher i-1 and philosopher i. */
#define LEFT_FORK(id)  (id)
#define RIGHT_FORK(id) (((id) + 1) % N)

/*
 * Every algorithm implements this interface. The simulation (common.c)
 * calls these hooks around the "eat" step of each philosopher.
 */
typedef struct {
    const char *name;                   /* command-line name            */
    const char *description;            /* one-line summary for menu    */
    void (*init)(void);                 /* optional, may be NULL        */
    void (*pickup_forks)(int id);       /* block until id may eat       */
    void (*putdown_forks)(int id);      /* release everything           */
    void (*cleanup)(void);              /* optional, may be NULL        */
} strategy_t;

/* Algorithms (one per .c file) */
extern const strategy_t naive_strategy;
extern const strategy_t ordered_strategy;
extern const strategy_t waiter_strategy;

/* Helpers provided by common.c */
void fork_lock(int fork_id);
void fork_unlock(int fork_id);
void say(int id, const char *fmt, ...);
void sleep_ms(int ms);

/* Runs the whole simulation; returns 0 on success. */
int run_simulation(const strategy_t *strategy, int meals_per_philosopher);

#endif