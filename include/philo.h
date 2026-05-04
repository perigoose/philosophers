#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define INT_MAX 2147483647

// Central structure that contains all the simulations's state
typedef struct s_data
{
	int		nb_philo;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	int		must_eat;
}	t_data;

// parsing.c
int	parse_args(int argc, char **argv, t_data *data);

#endif
