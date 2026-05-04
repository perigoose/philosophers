#include "philo.h"

static void	think(t_philo *philo)
{
	long	now;
	long	last;
	long	wait;

	pthread_mutex_lock(&philo->meal_lock);
	last = philo->last_meal_at;
	pthread_mutex_unlock(&philo->meal_lock);
	now = get_time_ms();
	wait = (philo->data->time_to_die - (now - last)
			- philo->data->time_to_eat) / 2;
	if (wait < 0)
		wait = 0;
	if (wait > 200)
		wait = 200;
	print_action(philo, MSG_THINK);
	if (wait > 0)
		ft_usleep(wait, philo->data);
}

static void	*lonely_routine(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	print_action(philo, MSG_FORK);
	while (!check_stop(philo->data))
		usleep(500);
	pthread_mutex_unlock(philo->left_fork);
	return (NULL);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	wait_ready(philo->data);
	if (philo->data->nb_philo == 1)
		return (lonely_routine(philo));
	if (philo->id % 2 == 0)
		ft_usleep(philo->data->time_to_eat / 2, philo->data);
	while (!check_stop(philo->data))
	{
		eat(philo);
		if (check_stop(philo->data))
			break ;
		print_action(philo, MSG_SLEEP);
		ft_usleep(philo->data->time_to_sleep, philo->data);
		think(philo);
	}
	return (NULL);
}
