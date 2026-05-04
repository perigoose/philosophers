#include "philo.h"

static void	join_philo_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
		pthread_join(data->philos[i++].thread, NULL);
}

static void	abort_threads(t_data *data, int nb_created)
{
	data->nb_philo = nb_created;
	pthread_mutex_lock(&data->ready_lock);
	data->ready = 1;
	pthread_mutex_unlock(&data->ready_lock);
	join_philo_threads(data);
}

static int	create_philo_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		if (pthread_create(&data->philos[i].thread, NULL, routine,
				&data->philos[i]))
			return (abort_threads(data, i), 0);
		i++;
	}
	return (1);
}

int	run_simulation(t_data *data)
{
	pthread_t	monitor_th;
	int			i;

	if (!create_philo_threads(data))
		return (0);
	if (pthread_create(&monitor_th, NULL, monitor, data))
	{
		pthread_mutex_lock(&data->stop_lock);
		data->stop = 1;
		pthread_mutex_unlock(&data->stop_lock);
		abort_threads(data, data->nb_philo);
		return (0);
	}
	data->start_at = get_time_ms();
	i = 0;
	while (i < data->nb_philo)
		data->philos[i++].last_meal_at = data->start_at;
	pthread_mutex_lock(&data->ready_lock);
	data->ready = 1;
	pthread_mutex_unlock(&data->ready_lock);
	join_philo_threads(data);
	pthread_join(monitor_th, NULL);
	return (1);
}
