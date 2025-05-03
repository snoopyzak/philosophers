#include "philo.h"

// SPINLOCK to sync philos start
void	wait_all_threads(t_data *data)
{
	while (!get_bool(&data-> data_mutex, data->all_threads_ready))
		;
}