#define _POSIX_C_SOURCE 200809L

#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "philosophers.h"

static pthread_mutex_t forks[N];
static pthread_mutex_t print_lock = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int id;
    const strategy_t *strategy;
    int meals;
} philosopher_args_t;

void fork_lock(int fork_id)   { pthread_mutex_lock(&forks[fork_id]); }
void fork_unlock(int fork_id) { pthread_mutex_unlock(&forks[fork_id]); }

void sleep_ms(int ms)
{
    struct timespec ts = { ms / 1000, (long)(ms % 1000) * 1000000L };
    nanosleep(&ts, NULL);
}

void say(int id, const char *fmt, ...)
{
    va_list ap;
    pthread_mutex_lock(&print_lock);
    printf("Philosopher %d ", id);
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    putchar('\n');
    fflush(stdout);
    pthread_mutex_unlock(&print_lock);
}

static void *philosopher(void *arg)
{
    philosopher_args_t *a = arg;
    unsigned int seed = (unsigned int)a->id * 7919u + 13u;

    for (int meal = 1; meal <= a->meals; meal++) {
        say(a->id, "is thinking");
        sleep_ms(100 + rand_r(&seed) % 200);

        a->strategy->pickup_forks(a->id);

        say(a->id, "is EATING (meal %d/%d)", meal, a->meals);
        sleep_ms(100 + rand_r(&seed) % 200);

        a->strategy->putdown_forks(a->id);
    }

    say(a->id, "is done and leaves the table");
    return NULL;
}

int run_simulation(const strategy_t *strategy, int meals)
{
    pthread_t threads[N];
    philosopher_args_t args[N];

    for (int i = 0; i < N; i++)
        pthread_mutex_init(&forks[i], NULL);
    if (strategy->init)
        strategy->init();

    for (int i = 0; i < N; i++) {
        args[i] = (philosopher_args_t){ i, strategy, meals };
        if (pthread_create(&threads[i], NULL, philosopher, &args[i]) != 0) {
            perror("pthread_create");
            return 1;
        }
    }
    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    if (strategy->cleanup)
        strategy->cleanup();
    for (int i = 0; i < N; i++)
        pthread_mutex_destroy(&forks[i]);

    puts("All philosophers finished. No deadlock!");
    return 0;
}