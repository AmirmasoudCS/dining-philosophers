/*
 * Naive solution: every philosopher grabs the left fork, then the right.
 *
 * DEADLOCK-PRONE: if all five grab their left fork at the same time, each
 * waits forever for the right fork held by a neighbor (circular wait).
 * A short sleep between the two grabs makes this happen almost every run.
 */

#include <stdio.h>

#include "philosophers.h"

static void pickup(int id)
{
    fork_lock(LEFT_FORK(id));
    say(id, "picked up left fork (%d)", LEFT_FORK(id));

    sleep_ms(100);   /* widen the race window so the deadlock shows up */

    fork_lock(RIGHT_FORK(id));
    say(id, "picked up right fork (%d)", RIGHT_FORK(id));
}

static void putdown(int id)
{
    fork_unlock(LEFT_FORK(id));
    fork_unlock(RIGHT_FORK(id));
}

static void init(void)
{
    puts("NAIVE mode: if the output stops, that's deadlock (Ctrl+C to quit).");
}

const strategy_t naive_strategy = {
    .name          = "naive",
    .description   = "Left then right fork. Deadlock-prone (demo of the problem).",
    .init          = init,
    .pickup_forks  = pickup,
    .putdown_forks = putdown,
    .cleanup       = NULL,
};