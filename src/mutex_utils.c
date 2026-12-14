#include <pthread.h>

#include "philo.h"

void set_mtx_long(pthread_mutex_t* lock, long* field, long value) {
    pthread_mutex_lock(lock);
    *field = value;
    pthread_mutex_unlock(lock);
}

long get_mtx_long(pthread_mutex_t* lock, const long* field) {
    long val;

    pthread_mutex_lock(lock);
    val = *field;
    pthread_mutex_unlock(lock);
    return val;
}

void set_mtx_int(pthread_mutex_t* lock, int* field, int value) {
    pthread_mutex_lock(lock);
    *field = value;
    pthread_mutex_unlock(lock);
}

int get_mtx_int(pthread_mutex_t* lock, const int* field) {
    int val;

    pthread_mutex_lock(lock);
    val = *field;
    pthread_mutex_unlock(lock);
    return val;
}
