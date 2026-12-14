#include <pthread.h>

#include "philo.h"

#define MSG_EAT "\033[3;33mis eating\033[m"

static void take_forks(philo_t* philo) {
    if (philo->id % 2 == 0) {
        pthread_mutex_lock(philo->right_fork);
        print_action(philo, MSG_FORK);
        pthread_mutex_lock(philo->left_fork);
        print_action(philo, MSG_FORK);
    } else {
        pthread_mutex_lock(philo->left_fork);
        print_action(philo, MSG_FORK);
        pthread_mutex_lock(philo->right_fork);
        print_action(philo, MSG_FORK);
    }
}

void eat(philo_t* philo) {
    take_forks(philo);
    set_mtx_long(&philo->meal_lock, &philo->last_meal_at, get_time_ms());
    print_action(philo, MSG_EAT);
    ft_usleep(philo->table->time_to_eat, philo->table);
    pthread_mutex_lock(&philo->meal_lock);
    philo->meals_eaten++;
    pthread_mutex_unlock(&philo->meal_lock);
    pthread_mutex_unlock(philo->left_fork);
    pthread_mutex_unlock(philo->right_fork);
}
