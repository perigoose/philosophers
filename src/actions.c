#include "philo.h"

static void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print_action(philo, MSG_FORK);
		pthread_mutex_lock(philo->left_fork);
		print_action(philo, MSG_FORK);
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_action(philo, MSG_FORK);
		pthread_mutex_lock(philo->right_fork);
		print_action(philo, MSG_FORK);
	}
}

void	eat(t_philo *philo)
{
	take_forks(philo);
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal_at = get_time_ms();
	pthread_mutex_unlock(&philo->meal_lock);
	print_action(philo, MSG_EAT);
	ft_usleep(philo->table->time_to_eat, philo->table);
	pthread_mutex_lock(&philo->meal_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_lock);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}
