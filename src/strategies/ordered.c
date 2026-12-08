/*
 * Resource ordering (resource hierarchy) solution.
 *
 * Forks are numbered 0..N-1 and every philosopher always picks up the
 * LOWER-numbered fork first. This breaks the "circular wait" condition,
 * so deadlock is impossible. (Philosopher N-1 uses forks N-1 and 0, so
 * it grabs fork 0 first, unlike the naive version.)
 */

#include "philosophers.h"

static void pickup(int id)
{
    int a = LEFT_FORK(id);
    int b = RIGHT_FORK(id);
    int first  = a < b ? a : b;
    int second = a < b ? b : a;

    fork_lock(first);
    fork_lock(second);
}

static void putdown(int id)
{
    fork_unlock(LEFT_FORK(id));
    fork_unlock(RIGHT_FORK(id));
}

const strategy_t ordered_strategy = {
    .name          = "ordered",
    .description   = "Always take the lower-numbered fork first. Deadlock-free.",
    .init          = NULL,
    .pickup_forks  = pickup,
    .putdown_forks = putdown,
    .cleanup       = NULL,
};