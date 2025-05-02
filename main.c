#include "philo.h"

//	arguments look like this: ./philo 5 {time to die} {time to eat} {time to sleep} maybe{number of meals[5]}
int	main(int ac, char **av)
{
	t_data_container	data;

	if (ac == 5 || ac == 6)
	{
		// correct input
		parse_input(&data, av);
		data_init(&data); // creating the actual thing
		dinner_start(&data);
		clean(&data);
	}
	else
	{
		// print error and exit
		error_exit("Wrong input:\n"
				"Correct is: ./philo 5 {time to die} {time to eat} {time to sleep} maybe{number of meals[5]}");
	}
}