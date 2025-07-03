#include "philo.h"

/*
	Module containing getters/setters to avoid writing LOCK UNLOCK redundantly
*/
// BOOL
void	set_bool(t_mutex *mutex, bool *dest, bool value)
{
	safe_mutex_handle(mutex, LOCK);
	*dest = value;
	safe_mutex_handle(mutex, UNLOCK);
}

bool	get_bool(t_mutex *mutex, bool *value)
{
	bool	ret;

	safe_mutex_handle(mutex, LOCK);
	// READING thread safe
	ret = *value;
	safe_mutex_handle(mutex, UNLOCK);
	return (ret);
}

// LONG
void	set_long(t_mutex *mutex, long *dest, long value)
{
	safe_mutex_handle(mutex, LOCK);
	*dest = value;
	safe_mutex_handle(mutex, UNLOCK);
}

long	get_long(t_mutex *mutex, long *value)
{
	long	ret;

	safe_mutex_handle(mutex, LOCK);
	ret = *value;
	safe_mutex_handle(mutex, UNLOCK);
	return (ret);
}

// REDUNDANT?.. NAH!
bool	simulation_finished(t_data *data)
{
	return (get_bool(&data->data_mutex, &data->end_simulation));
}