#include "philo.h"
int	main(int argc, char **argv)
{
	t_table	table;

	if (!parse_args(argc, argv, &table))
		return (printf("Usage: <nb_philo> <ttd> <tte> <tts> [nb_meals]\n"), 1);
	if (table.must_eat == 0)
		return (0);
	if (!init_simulation(&table))
		return (cleanup(&table), 1);
	if (!run_simulation(&table))
		return (cleanup(&table), 1);
	cleanup(&table);
	return (0);
}
