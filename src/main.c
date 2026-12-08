/*
 * Dining Philosophers launcher.
 *
 *   ./dining                      interactive menu
 *   ./dining <algorithm> [meals]  run one algorithm directly
 *   ./dining list                 list algorithms
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "philosophers.h"

#define DEFAULT_MEALS 5

static const strategy_t *strategies[] = {
    &naive_strategy,
    &ordered_strategy,
    &waiter_strategy,
};
#define NUM_STRATEGIES (sizeof strategies / sizeof strategies[0])

static void list_strategies(void)
{
    puts("Available algorithms:");
    for (size_t i = 0; i < NUM_STRATEGIES; i++)
        printf("  %zu) %-8s - %s\n", i + 1, strategies[i]->name,
               strategies[i]->description);
}

static void usage(const char *prog)
{
    printf("Usage: %s [algorithm] [meals]\n\n", prog);
    list_strategies();
    printf("\nWith no arguments, an interactive menu is shown.\n");
}

static const strategy_t *find_strategy(const char *name)
{
    for (size_t i = 0; i < NUM_STRATEGIES; i++)
        if (strcmp(name, strategies[i]->name) == 0)
            return strategies[i];
    return NULL;
}

static const strategy_t *choose_from_menu(void)
{
    char line[64];

    list_strategies();
    printf("Choose an algorithm (1-%zu): ", NUM_STRATEGIES);
    if (!fgets(line, sizeof line, stdin))
        return NULL;

    long choice = strtol(line, NULL, 10);
    if (choice < 1 || (size_t)choice > NUM_STRATEGIES)
        return NULL;
    return strategies[choice - 1];
}

int main(int argc, char **argv)
{
    const strategy_t *chosen;
    int meals = DEFAULT_MEALS;

    if (argc >= 2 && (strcmp(argv[1], "list") == 0 ||
                      strcmp(argv[1], "-h") == 0 ||
                      strcmp(argv[1], "--help") == 0)) {
        usage(argv[0]);
        return 0;
    }

    if (argc >= 2) {
        chosen = find_strategy(argv[1]);
        if (!chosen) {
            fprintf(stderr, "Unknown algorithm: %s\n\n", argv[1]);
            usage(argv[0]);
            return 1;
        }
    } else {
        chosen = choose_from_menu();
        if (!chosen) {
            fprintf(stderr, "Invalid choice.\n");
            return 1;
        }
    }

    if (argc >= 3) {
        meals = atoi(argv[2]);
        if (meals <= 0) {
            fprintf(stderr, "Meals must be a positive number.\n");
            return 1;
        }
    }

    printf("\n=== Running '%s' with %d philosophers, %d meals each ===\n\n",
           chosen->name, N, meals);
    return run_simulation(chosen, meals);
}