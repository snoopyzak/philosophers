#include "philo.h"

// SPINLOCK to sync philos start
void	wait_all_threads(t_data *data)
{
	while (!get_bool(&data-> data_mutex, &data->all_threads_ready))
		usleep(100);
}

/*
	monitor busy waits until all threads are not running
*/
bool	all_threads_running(t_mutex *mutex, long *threads, long philo_nbr)
{
	bool	ret;

	ret = false;
	safe_mutex_handle(mutex, LOCK);
	if (*threads == philo_nbr)
		ret = true;
	safe_mutex_handle(mutex, UNLOCK);
	return (ret);
}

// increase running threads counter to synchro with the monitor
void	increase_long(t_mutex *mutex, long *value)
{
	safe_mutex_handle(mutex, LOCK);
	(*value)++;
	safe_mutex_handle(mutex, UNLOCK);
}