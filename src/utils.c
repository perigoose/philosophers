#include <pthread.h>
#include <stdio.h>
#include <time.h>

#include "philo.h"

int check_stop(table_t* table) { return get_mtx_int(&table->stop_lock, &table->stop); }

// Sleeps for us microseconds (usleep was removed from POSIX in 2008)
void sleep_us(long us) {
    struct timespec ts;

    ts.tv_sec = us / 1000000;
    ts.tv_nsec = (us % 1000000) * 1000;
    nanosleep(&ts, NULL);
}

// Sleeps for ms milliseconds, returns early if the simulation stops
void sleep_ms(long ms, table_t* table) {
    long start;

    start = get_time_ms();
    while (get_time_ms() - start < ms) {
        if (check_stop(table)) {
            return;
        }
        sleep_us(200);
    }
}

void wait_ready(table_t* table) {
    while (!get_mtx_int(&table->ready_lock, &table->ready)) {
        sleep_us(50);
    }
}

// Monotonic: never jumps when the system clock is adjusted (NTP, user)
long get_time_ms(void) {
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000L + ts.tv_nsec / 1000000;
}

void print_action(philo_t* philo, const char* action) {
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
