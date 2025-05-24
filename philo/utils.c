#include "philo.h"

// gettimeofday {SECONDS MILISECONDS MICROSECONDS}
long	gettime(t_time_code time_code)
{
	struct	timeval	tv;

	if (gettimeofday(&tv, NULL))
		error_exit("gettimeofday failed");
	if (SECOND == time_code)
		return (tv.tv_sec + (tv.tv_usec / 1e6));
	else if (MILLISECOND == time_code)
		return ((tv.tv_sec * 1e3) + (tv.tv_usec / 1e3));
	else if (MICROSECOND == time_code)
		return ((tv.tv_sec * 1e6) + tv.tv_usec);
	else
		error_exit("Wrong input to gettime!");
	return (69);
}

/*
	precise usleep function!
	is the sim finished?

	1- usleep most of the time not CPU intensive
	2- refine last microsecs with spinlock
*/
// void	precise_usleep(long usec, t_data *data)
// {
// 	long	start;
// 	long	elapsed;
// 	long	remaining;

// 	start = gettime(MICROSECOND);
// 	while (gettime(MICROSECOND) - start < usec)
// 	{
// 		// 1)-
// 		if (simulation_finished(data))
// 			break ;
// 		elapsed = gettime(MICROSECOND) - start;
// 		remaining = usec - elapsed;
// 		// to get a spinlock threshold
// 		if (remaining > 1e3)
// 			usleep(remaining / 2);
// 		else
// 		{
// 			// SPINLOCK
// 			while (gettime(MICROSECOND) - start < usec)
// 				;
// 		}
// 	}
// }

void	precise_usleep(long duration, t_data *data)
{
	long	start;

	start = gettime(MICROSECOND);
	while (!simulation_finished(data))
	{
		if (gettime(MICROSECOND) - start >= duration)
			break;
		usleep(100);
	}
}

void	clean(t_data *data)
{
	t_philo	*philo;
	int		i;

	i = -1;
	while (++i < data->num_philos)
	{
		philo = data->philos + i;
		safe_mutex_handle(&philo->philo_mutex, DESTROY);
	}
	safe_mutex_handle(&data->write_mutex, DESTROY);
	safe_mutex_handle(&data->data_mutex, DESTROY);
	free (data->forks);
	free (data->philos);
}

void	error_exit(const char *error)
{
	printf("%s\n", error);
	exit(EXIT_FAILURE);
}
