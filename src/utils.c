#include <pthread.h>
#include <stdio.h>
#include <sys/time.h>

#include "philo.h"

long get_time_ms(void) {
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000L + tv.tv_usec / 1000;
}

void wait_ready(table_t* table) {
    while (!get_mtx_int(&table->ready_lock, &table->ready)) {
        usleep(50);
    }
}

void print_action(philo_t* philo, char* action) {
    long timestamp;

    pthread_mutex_lock(&philo->table->print_lock);
    if (get_mtx_int(&philo->table->stop_lock, &philo->table->stop)) {
        pthread_mutex_unlock(&philo->table->print_lock);
        return;
    }
    timestamp = get_time_ms() - philo->table->start_at;
    printf("\033[2m%ld\033[m %d %s\n", timestamp, philo->id, action);
    pthread_mutex_unlock(&philo->table->print_lock);
}

void ft_usleep(long ms, table_t* table) {
    long start;

    start = get_time_ms();
    while (get_time_ms() - start < ms) {
        if (check_stop(table)) {
            return;
        }
        usleep(200);
    }
}

int check_stop(table_t* table) { return get_mtx_int(&table->stop_lock, &table->stop); }
