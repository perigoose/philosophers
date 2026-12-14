#include <pthread.h>

#include "philo.h"

static void join_philo_threads(table_t* table) {
    int i;

    i = 0;
    while (i < table->nb_philo) {
        pthread_join(table->philos[i++].thread, NULL);
    }
}

static void abort_threads(table_t* table, int nb_created) {
    table->nb_philo = nb_created;
    set_mtx_int(&table->ready_lock, &table->ready, 1);
    join_philo_threads(table);
}

static int create_philo_threads(table_t* table) {
    int i;

    i = 0;
    while (i < table->nb_philo) {
        if (pthread_create(&table->philos[i].thread, NULL, routine, &table->philos[i])) {
            abort_threads(table, i);
            return 0;
        }
        i++;
    }
    return 1;
}

int run_simulation(table_t* table) {
    pthread_t monitor_th;
    int i;

    if (!create_philo_threads(table)) {
        return 0;
    }
    if (pthread_create(&monitor_th, NULL, monitor, table)) {
        set_mtx_int(&table->stop_lock, &table->stop, 1);
        abort_threads(table, table->nb_philo);
        return 0;
    }
    table->start_at = get_time_ms();
    i = -1;
    while (++i < table->nb_philo) {
        set_mtx_long(&table->philos[i].meal_lock, &table->philos[i].last_meal_at, table->start_at);
    }
    set_mtx_int(&table->ready_lock, &table->ready, 1);
    join_philo_threads(table);
    pthread_join(monitor_th, NULL);
    return 1;
}
