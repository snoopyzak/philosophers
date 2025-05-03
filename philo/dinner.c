#include "philo.h"

/*
	0- wait all philos, start synch
	1- infinite loop philo
*/
void	*dinner_simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	wait_all_threads(philo->data);//TODO

	return (NULL);
}

/* 
	if no meals, return 0.
	if only one philosopher : ad hoc function
	1- create all threads (all philos)
	2- create a monitor thread -> check situation of philo (death)
	3- sync the start of the simulation
		pthread_create -> philo starts running!
			every philosopher starts simultaniously
	4- join everyone
*/
void	dinner_start(t_data *data)
{
	int	i;

	i = -1;
	if (data->num_limit_meals == 0)
		return ;
	else if (data->num_philos == 1)
		;//TODO
	else
	{
		while (i++ < data->num_philos)
			safe_thread_handle(&data->philos[i].thread_id, dinner_simulation, 
				&data->philos[i], CREATE);
	}	// now all threads are ready !
	
}