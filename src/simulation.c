#include "philo.h"

static void	join_philo_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nb_philo)
		pthread_join(table->philos[i++].thread, NULL);
}

static void	abort_threads(t_table *table, int nb_created)
{
	table->nb_philo = nb_created;
	pthread_mutex_lock(&table->ready_lock);
	table->ready = 1;
	pthread_mutex_unlock(&table->ready_lock);
	join_philo_threads(table);
}

static int	create_philo_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->nb_philo)
	{
		if (pthread_create(&table->philos[i].thread, NULL, routine,
				&table->philos[i]))
			return (abort_threads(table, i), 0);
		i++;
	}
	return (1);
}

int	run_simulation(t_table *table)
{
	pthread_t	monitor_th;
	int			i;

	if (!create_philo_threads(table))
		return (0);
	if (pthread_create(&monitor_th, NULL, monitor, table))
	{
		pthread_mutex_lock(&table->stop_lock);
		table->stop = 1;
		pthread_mutex_unlock(&table->stop_lock);
		abort_threads(table, table->nb_philo);
		return (0);
	}
	table->start_at = get_time_ms();
	i = 0;
	while (i < table->nb_philo)
		table->philos[i++].last_meal_at = table->start_at;
	pthread_mutex_lock(&table->ready_lock);
	table->ready = 1;
	pthread_mutex_unlock(&table->ready_lock);
	join_philo_threads(table);
	pthread_join(monitor_th, NULL);
	return (1);
}
