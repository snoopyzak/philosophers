#include "philo.h"

/*
	last_meal_________________last_meal if gap is > than time_to_die we set return value to true. simple.
	BUT maybe philo is full?
*/
static	bool	philo_died(t_philo *philo)
{
	long	elapsed;
	long	t_to_die;

	if (get_bool(&philo->philo_mutex, &philo->is_full))
		return (false);
	elapsed = gettime(MILLISECOND) - get_long(&philo->philo_mutex, &philo->last_meal_time);
	// convert back to millisecond
	t_to_die = philo->data->time_to_die; // t_to_die = philo->data->time_to_die / 1e3;
	if (elapsed > t_to_die)
		return (true);
	else
		return (false);
}

void	*monitor_dinner(void *table)
{
	int		i;
	t_data	*data;

	data = (t_data *)table;
	// make sure all philos are running
	// spinlock till all threads run
	while (!all_threads_running(&data->data_mutex, &data->threads_running_nbr, data->num_philos))
		usleep(100);
	while (!simulation_finished(data))
	{
		i = -1;
		while (++i < data->num_philos && !simulation_finished(data))
		{
			if (philo_died(data->philos + i))
			{
				set_bool(&data->data_mutex, &data->end_simulation, true);
				write_status(DIED, data->philos + i, DEBUG_MODE);
				break ;
			}
		}

	}
	return (NULL);
}