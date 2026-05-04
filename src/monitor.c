#include "philo.h"

static int	check_philo_death(t_philo *philo)
{
	long	now;
	long	last;

	pthread_mutex_lock(&philo->meal_lock);
	last = philo->last_meal_at;
	pthread_mutex_unlock(&philo->meal_lock);
	now = get_time_ms();
	if (now - last > philo->data->time_to_die)
	{
		pthread_mutex_lock(&philo->data->print_lock);
		pthread_mutex_lock(&philo->data->stop_lock);
		philo->data->stop = 1;
		pthread_mutex_unlock(&philo->data->stop_lock);
		printf("\033[2m%ld\033[m \033[1m%d %s\n",
			now - philo->data->start_at, philo->id, MSG_DIED);
		pthread_mutex_unlock(&philo->data->print_lock);
		return (1);
	}
	return (0);
}

static int	all_philos_full(t_data *data)
{
	int	i;
	int	full_count;
	int	meals;

	if (data->must_eat < 0)
		return (0);
	i = 0;
	full_count = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_lock(&data->philos[i].meal_lock);
		meals = data->philos[i].meals_eaten;
		pthread_mutex_unlock(&data->philos[i].meal_lock);
		if (meals >= data->must_eat)
			full_count++;
		i++;
	}
	if (full_count == data->nb_philo)
	{
		pthread_mutex_lock(&data->stop_lock);
		data->stop = 1;
		pthread_mutex_unlock(&data->stop_lock);
		return (1);
	}
	return (0);
}

void	*monitor(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	wait_ready(data);
	while (!check_stop(data))
	{
		i = 0;
		while (i < data->nb_philo)
			if (check_philo_death(&data->philos[i++]))
				return (NULL);
		if (all_philos_full(data))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}
