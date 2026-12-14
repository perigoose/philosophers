#include <pthread.h>

#include "philo.h"

#define MSG_THINK "\033[3;35mis thinking\033[m"
#define MSG_SLEEP "\033[3;34mis sleeping\033[m"

static void think(philo_t* philo) {
    long now;
    long last;
    long wait;

    last = get_mtx_long(&philo->meal_lock, &philo->last_meal_at);
    now = get_time_ms();
    wait = (philo->table->time_to_die - (now - last) - philo->table->time_to_eat) / 2;
    if (wait < 0) {
        wait = 0;
    }
    if (wait > 200) {
        wait = 200;
    }
    print_action(philo, MSG_THINK);
    if (wait > 0) {
        ft_usleep(wait, philo->table);
    }
}

static void* lonely_routine(philo_t* philo) {
    pthread_mutex_lock(philo->left_fork);
    print_action(philo, MSG_FORK);
    while (!check_stop(philo->table)) {
        usleep(500);
    }
    pthread_mutex_unlock(philo->left_fork);
    return NULL;
}

void* routine(void* arg) {
    philo_t* philo;

    philo = (philo_t*)arg;
    wait_ready(philo->table);
    if (philo->table->nb_philo == 1) {
        return lonely_routine(philo);
    }
    if (philo->id % 2 == 0) {
        ft_usleep(philo->table->time_to_eat / 2, philo->table);
    }
    while (!check_stop(philo->table)) {
        eat(philo);
        if (check_stop(philo->table)) {
            break;
        }
        print_action(philo, MSG_SLEEP);
        ft_usleep(philo->table->time_to_sleep, philo->table);
        think(philo);
    }
    return NULL;
}
