#include "philo.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (!parse_args(argc, argv, &data))
		return (printf("Error: invalid arguments\n"), 1);
	if (data.must_eat == 0)
		return (0);
	if (!init_simulation(&data))
		return (cleanup(&data), 1);
	if (!run_simulation(&data))
		return (cleanup(&data), 1);
	cleanup(&data);
	return (0);
}
