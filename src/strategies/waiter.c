/*
 * Waiter solution: at most N-1 philosophers may try to eat at once.
 *
 * With only 4 philosophers competing for 5 forks, at least one of them
 * can always get both forks, so the system can never deadlock.
 *
 * The "waiter" is a counting semaphore built from a mutex and a condition
 * variable (portable: unnamed POSIX semaphores don't exist on macOS).
 */

#include <pthread.h>

#include "philosophers.h"

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  seat_free = PTHREAD_COND_INITIALIZER;
static int seats_available;

static void init(void)
{
    seats_available = N - 1;
}

static void pickup(int id)
{
    pthread_mutex_lock(&lock);
    while (seats_available == 0)
        pthread_cond_wait(&seat_free, &lock);
    seats_available--;
    pthread_mutex_unlock(&lock);

    fork_lock(LEFT_FORK(id));
    fork_lock(RIGHT_FORK(id));
}

static void putdown(int id)
{
    fork_unlock(LEFT_FORK(id));
    fork_unlock(RIGHT_FORK(id));

    pthread_mutex_lock(&lock);
    seats_available++;
    pthread_cond_signal(&seat_free);
    pthread_mutex_unlock(&lock);
}

const strategy_t waiter_strategy = {
    .name          = "waiter",
    .description   = "Allow at most N-1 philosophers at the table. Deadlock-free.",
    .init          = init,
    .pickup_forks  = pickup,
    .putdown_forks = putdown,
    .cleanup       = NULL,
};