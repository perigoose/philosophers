#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000);
}

void	wait_ready(t_table *table)
{
	int	ready;

	while (1)
	{
		pthread_mutex_lock(&table->ready_lock);
		ready = table->ready;
		pthread_mutex_unlock(&table->ready_lock);
		if (ready)
			return ;
		usleep(50);
	}
}

void	print_action(t_philo *philo, char *action)
{
	long	timestamp;

	pthread_mutex_lock(&philo->table->print_lock);
	pthread_mutex_lock(&philo->table->stop_lock);
	if (philo->table->stop)
	{
		pthread_mutex_unlock(&philo->table->stop_lock);
		pthread_mutex_unlock(&philo->table->print_lock);
		return ;
	}
	pthread_mutex_unlock(&philo->table->stop_lock);
	timestamp = get_time_ms() - philo->table->start_at;
	printf("\033[2m%ld\033[m %d %s\n", timestamp, philo->id, action);
	pthread_mutex_unlock(&philo->table->print_lock);
}

void	ft_usleep(long ms, t_table *table)
{
	long	start;
	int		stop;

	start = get_time_ms();
	while (get_time_ms() - start < ms)
	{
		pthread_mutex_lock(&table->stop_lock);
		stop = table->stop;
		pthread_mutex_unlock(&table->stop_lock);
		if (stop)
			return ;
		usleep(200);
	}
}

int	check_stop(t_table *table)
{
	int	stop;

	pthread_mutex_lock(&table->stop_lock);
	stop = table->stop;
	pthread_mutex_unlock(&table->stop_lock);
	return (stop);
}
