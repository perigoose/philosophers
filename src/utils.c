#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000);
}

void	wait_ready(t_data *data)
{
	int	ready;

	while (1)
	{
		pthread_mutex_lock(&data->ready_lock);
		ready = data->ready;
		pthread_mutex_unlock(&data->ready_lock);
		if (ready)
			return ;
		usleep(50);
	}
}

void	print_action(t_philo *philo, char *action)
{
	long	timestamp;

	pthread_mutex_lock(&philo->data->print_lock);
	pthread_mutex_lock(&philo->data->stop_lock);
	if (philo->data->stop)
	{
		pthread_mutex_unlock(&philo->data->stop_lock);
		pthread_mutex_unlock(&philo->data->print_lock);
		return ;
	}
	pthread_mutex_unlock(&philo->data->stop_lock);
	timestamp = get_time_ms() - philo->data->start_at;
	printf("\033[2m%ld\033[m %d %s\n", timestamp, philo->id, action);
	pthread_mutex_unlock(&philo->data->print_lock);
}

void	ft_usleep(long ms, t_data *data)
{
	long	start;
	int		stop;

	start = get_time_ms();
	while (get_time_ms() - start < ms)
	{
		pthread_mutex_lock(&data->stop_lock);
		stop = data->stop;
		pthread_mutex_unlock(&data->stop_lock);
		if (stop)
			return ;
		usleep(200);
	}
}

int	check_stop(t_data *data)
{
	int	stop;

	pthread_mutex_lock(&data->stop_lock);
	stop = data->stop;
	pthread_mutex_unlock(&data->stop_lock);
	return (stop);
}
