#include "philo.h"

void	cleanup(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->forks_initialized)
		pthread_mutex_destroy(&data->forks[i++]);
	free(data->forks);
	i = 0;
	while (i < data->philos_initialized)
		pthread_mutex_destroy(&data->philos[i++].meal_lock);
	free(data->philos);
	if (data->locks_initialized >= 1)
		pthread_mutex_destroy(&data->print_lock);
	if (data->locks_initialized >= 2)
		pthread_mutex_destroy(&data->ready_lock);
	if (data->locks_initialized >= 3)
		pthread_mutex_destroy(&data->stop_lock);
}
