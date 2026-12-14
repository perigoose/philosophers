#include <pthread.h>
#include <stdlib.h>

#include "philo.h"

void cleanup(table_t* table) {
    int i;

    i = 0;
    while (i < table->forks_initialized) {
        pthread_mutex_destroy(&table->forks[i++]);
    }
    free(table->forks);
    i = 0;
    while (i < table->philos_initialized) {
        pthread_mutex_destroy(&table->philos[i++].meal_lock);
    }
    free(table->philos);
    if (table->locks_initialized >= 1) {
        pthread_mutex_destroy(&table->print_lock);
    }
    if (table->locks_initialized >= 2) {
        pthread_mutex_destroy(&table->ready_lock);
    }
    if (table->locks_initialized >= 3) {
        pthread_mutex_destroy(&table->stop_lock);
    }
}
