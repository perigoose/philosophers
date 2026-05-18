#include "philo.h"

static int	check_philo_death(t_philo *philo)
{
	long	now;
	long	last;

	pthread_mutex_lock(&philo->meal_lock);
	last = philo->last_meal_at;
	pthread_mutex_unlock(&philo->meal_lock);
	now = get_time_ms();
	if (now - last > philo->table->time_to_die)
	{
		pthread_mutex_lock(&philo->table->print_lock);
		pthread_mutex_lock(&philo->table->stop_lock);
		philo->table->stop = 1;
		pthread_mutex_unlock(&philo->table->stop_lock);
		printf("\033[2m%ld\033[m \033[1m%d %s\n",
			now - philo->table->start_at, philo->id, MSG_DIED);
		pthread_mutex_unlock(&philo->table->print_lock);
		return (1);
	}
	return (0);
}

static int	all_philos_full(t_table *table)
{
	int	i;
	int	full_count;
	int	meals;

	if (table->must_eat < 0)
		return (0);
	i = 0;
	full_count = 0;
	while (i < table->nb_philo)
	{
		pthread_mutex_lock(&table->philos[i].meal_lock);
		meals = table->philos[i].meals_eaten;
		pthread_mutex_unlock(&table->philos[i].meal_lock);
		if (meals >= table->must_eat)
			full_count++;
		i++;
	}
	if (full_count == table->nb_philo)
	{
		pthread_mutex_lock(&table->stop_lock);
		table->stop = 1;
		pthread_mutex_unlock(&table->stop_lock);
		return (1);
	}
	return (0);
}

void	*monitor(void *arg)
{
	t_table	*table;
	int		i;

	table = (t_table *)arg;
	wait_ready(table);
	while (!check_stop(table))
	{
		i = 0;
		while (i < table->nb_philo)
			if (check_philo_death(&table->philos[i++]))
				return (NULL);
		if (all_philos_full(table))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}
