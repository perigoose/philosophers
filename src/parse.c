#include "philo.h"

static int	ft_atoi_safe(const char *str, int *out)
{
	long	res;

	if (!str || !*str)
		return (0);
	res = 0;
	if (*str == '+')
		str++;
	if (!*str)
		return (0);
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (0);
		res = res * 10 + *str - '0';
		if (res > INT_MAX)
			return (0);
		str++;
	}
	*out = (int)res;
	return (1);
}

static int	validate_args(int argc, int *args)
{
	int	i;

	i = 0;
	while (i <= 3)
		if (args[i++] <= 0)
			return (0);
	if (argc == 6 && args[4] < 0)
		return (0);
	return (1);
}

int	parse_args(int argc, char **argv, t_table *table)
{
	int	args[5];
	int	i;

	if (argc != 5 && argc != 6)
		return (0);
	i = 0;
	while (i <= argc - 2)
	{
		if (!ft_atoi_safe(argv[i + 1], &args[i]))
			return (0);
		i++;
	}
	if (!validate_args(argc, args))
		return (0);
	table->nb_philo = args[0];
	table->time_to_die = args[1];
	table->time_to_eat = args[2];
	table->time_to_sleep = args[3];
	table->must_eat = -1;
	if (argc == 6)
		table->must_eat = args[4];
	return (1);
}
