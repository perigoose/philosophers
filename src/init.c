#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#include "philo.h"

static int init_locks(table_t* table) {
    if (pthread_mutex_init(&table->print_lock, NULL)) {
        return 0;
    }
    table->locks_initialized = 1;
    if (pthread_mutex_init(&table->ready_lock, NULL)) {
        return 0;
    }
    table->locks_initialized = 2;
    if (pthread_mutex_init(&table->stop_lock, NULL)) {
        return 0;
    }
    table->locks_initialized = 3;
    return 1;
}

static int init_forks(table_t* table) {
    int i;

    table->forks = malloc(table->nb_philo * sizeof(pthread_mutex_t));
    if (!table->forks) {
        return 0;
    }
    i = 0;
    while (i < table->nb_philo) {
        if (pthread_mutex_init(&table->forks[i], NULL)) {
            return 0;
        }
        table->forks_initialized = i + 1;
        i++;
    }
    return 1;
}

static int init_philos(table_t* table) {
    int i;

    table->philos = malloc(table->nb_philo * sizeof(philo_t));
    if (!table->philos) {
        return 0;
    }
    i = 0;
    while (i < table->nb_philo) {
        memset(&table->philos[i], 0, sizeof(philo_t));
        table->philos[i].id = i + 1;
        table->philos[i].table = table;
        table->philos[i].left_fork = &table->forks[i];
        table->philos[i].right_fork = &table->forks[(i + 1) % table->nb_philo];
        if (pthread_mutex_init(&table->philos[i].meal_lock, NULL)) {
            return 0;
        }
        table->philos_initialized = i + 1;
        i++;
    }
    return 1;
}

int init_simulation(table_t* table) {
    if (!init_locks(table)) {
        return 0;
    }
    if (!init_forks(table)) {
        return 0;
    }
    if (!init_philos(table)) {
        return 0;
    }
    return 1;
}
