#include "philo.h"

int	main(int argc, char **argv)
{
	t_data		data;

	if (!parse_args(argc, argv, &data))
		return (printf("Error: invalid arguments\n"), 1);
	printf("nb_philo: %d\n", data.nb_philo);
	printf("time_to_die: %ld\n", data.time_to_die);
	printf("time_to_eat: %ld\n", data.time_to_eat);
	printf("time_to_sleep: %ld\n", data.time_to_sleep);
	printf("must_eat: %d\n", data.must_eat);
	return (0);
}
