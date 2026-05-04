#include "philo.h"

static int	init_locks(t_data *data)
{
	if (pthread_mutex_init(&data->print_lock, NULL))
		return (0);
	data->locks_initialized = 1;
	if (pthread_mutex_init(&data->ready_lock, NULL))
		return (0);
	data->locks_initialized = 2;
	if (pthread_mutex_init(&data->stop_lock, NULL))
		return (0);
	data->locks_initialized = 3;
	return (1);
}

static int	init_forks(t_data *data)
{
	int	i;

	data->forks = malloc(data->nb_philo * sizeof(pthread_mutex_t));
	if (!data->forks)
		return (0);
	i = 0;
	while (i < data->nb_philo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
			return (0);
		data->forks_initialized = i + 1;
		i++;
	}
	return (1);
}

static int	init_philos(t_data *data)
{
	int	i;

	data->philos = malloc(data->nb_philo * sizeof(t_philo));
	if (!data->philos)
		return (0);
	i = 0;
	while (i < data->nb_philo)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal_at = 0;
		data->philos[i].data = data;
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1) % data->nb_philo];
		if (pthread_mutex_init(&data->philos[i].meal_lock, NULL))
			return (0);
		data->philos_initialized = i + 1;
		i++;
	}
	return (1);
}

int	init_simulation(t_data *data)
{
	data->ready = 0;
	data->stop = 0;
	data->start_at = 0;
	data->forks = NULL;
	data->philos = NULL;
	data->locks_initialized = 0;
	data->forks_initialized = 0;
	data->philos_initialized = 0;
	if (!init_locks(data))
		return (0);
	if (!init_forks(data))
		return (0);
	if (!init_philos(data))
		return (0);
	return (1);
}
