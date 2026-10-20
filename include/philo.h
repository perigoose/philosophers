#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# define INT_MAX	2147483647
# define MSG_FORK	"\033[3;31mhas taken a fork\033[m"
# define MSG_EAT	"\033[3;33mis eating\033[m"
# define MSG_SLEEP	"\033[3;34mis sleeping\033[m"
# define MSG_THINK	"\033[3;35mis thinking\033[m"
# define MSG_DIED	"\033[3;101mdied\033[m"

typedef struct s_table	t_table;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal_at;
	pthread_t		thread;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_table			*table;
}	t_philo;

struct s_table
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

// actions.c
void	eat(t_philo *philo);

// cleanup.c
void	cleanup(t_table *table);

// init.c
int		init_simulation(t_table *table);

// monitor.c
void	*monitor(void *arg);

// mutex_utils.c
void	set_mtx_long(pthread_mutex_t *lock, long *field, long value);
long	get_mtx_long(pthread_mutex_t *lock, const long *field);
void	set_mtx_int(pthread_mutex_t *lock, int *field, int value);
int		get_mtx_int(pthread_mutex_t *lock, const int *field);

// parse.c
int		parse_args(int argc, char **argv, t_table *table);

// routine.c
void	*routine(void *arg);

// run.c
int		run_simulation(t_table *table);

// utils.c
long	get_time_ms(void);
void	wait_ready(t_table *table);
void	ft_usleep(long ms, t_table *table);
void	print_action(t_philo *philo, char *action);
int		check_stop(t_table *table);

#endif
