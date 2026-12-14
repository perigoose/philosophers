#include <pthread.h>
#include <stdio.h>

#include "philo.h"

#define MSG_DIED "\033[3;101mdied\033[m"

static int check_philo_death(philo_t* philo) {
    long now;
    long last;

    last = get_mtx_long(&philo->meal_lock, &philo->last_meal_at);
    now = get_time_ms();
    if (now - last > philo->table->time_to_die) {
        pthread_mutex_lock(&philo->table->print_lock);
        set_mtx_int(&philo->table->stop_lock, &philo->table->stop, 1);
        printf("\033[2m%ld\033[m \033[1m%d %s\n", now - philo->table->start_at, philo->id,
               MSG_DIED);
        pthread_mutex_unlock(&philo->table->print_lock);
        return 1;
    }
    return 0;
}

static int all_philos_full(table_t* table) {
    int i;
    int full_count;

    if (table->must_eat < 0) {
        return 0;
    }
    i = -1;
    full_count = 0;
    while (++i < table->nb_philo) {
        if (get_mtx_int(&table->philos[i].meal_lock, &table->philos[i].meals_eaten) >=
            table->must_eat) {
            full_count++;
        }
    }
    if (full_count == table->nb_philo) {
        set_mtx_int(&table->stop_lock, &table->stop, 1);
        return 1;
    }
    return 0;
}

void* monitor(void* arg) {
    table_t* table;
    int i;

    table = (table_t*)arg;
    wait_ready(table);
    while (!check_stop(table)) {
        i = 0;
        while (i < table->nb_philo) {
            if (check_philo_death(&table->philos[i++])) {
                return NULL;
            }
        }
        if (all_philos_full(table)) {
            return NULL;
        }
        sleep_us(500);
    }
    return NULL;
}
