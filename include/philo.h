#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>

# define INT_MAX 2147483647

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_at;
	pthread_t		thread;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}	t_philo;

struct s_data
{
	int				nb_philo;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat;
	int				ready;
	int				stop;
	long			start_at;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	ready_lock;
	pthread_mutex_t	stop_lock;
	pthread_mutex_t	*forks;
	t_philo			*philos;
	int				locks_initialized;
	int				forks_initialized;
	int				philos_initialized;
};

// cleanup.c
void	cleanup(t_data *data);

// init.c
int	init_simulation(t_data *data);

// parsing.c
int	parse_args(int argc, char **argv, t_data *data);

#endif
