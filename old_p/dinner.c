#include "philo.h"

static	void	thinking(t_philo *philo)
{
	write_status(THINKING, philo, DEBUG_MODE);
}

/*
	same algo but:
		1- fake to lock the fork
		2- sleep until the monitor will bust it
*/
void	*lone_philo(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	wait_all_threads(philo->data);
	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILLISECOND));
	increase_long(&philo->data->data_mutex, &philo->data->threads_running_nbr);
	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	while (!simulation_finished(philo->data))
		usleep(200);
	return (NULL);
}

/*
	eat routine:
		1- grab the forks
			i dont worry about left right
		2- eat : write eat, update last meal, update meals counter
			eventually bool full
		3- release the forks
*/
// static	void	eat(t_philo *philo)
// {
// 	// 1-
// 	safe_mutex_handle(&philo->first_fork->fork, LOCK);
// 	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
// 	safe_mutex_handle(&philo->second_fork->fork, LOCK);
// 	write_status(TAKE_SECOND_FORK, philo, DEBUG_MODE);
// 	// 2-
// 	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILLISECOND));
// 	philo->meals_count++;
// 	write_status(EATING, philo, DEBUG_MODE);
// 	precise_usleep(philo->data->time_to_eat, philo->data);
// 	if (philo->data->num_limit_meals > 0
// 		&& philo->meals_count == philo->data->num_limit_meals)
// 		set_bool(&philo->philo_mutex, &philo->is_full, true);
// 	// 3-
// 	safe_mutex_handle(&philo->first_fork->fork, UNLOCK);
// 	safe_mutex_handle(&philo->second_fork->fork, UNLOCK);
// } FIRST

static void	eat(t_philo *philo)
{
	// Assume forks are acquired properly before this

	write_status(EATING, philo, DEBUG_MODE);
	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILLISECOND));
	philo->meals_count++;

	if (philo->data->num_limit_meals > 0 &&
		philo->meals_count >= philo->data->num_limit_meals)
	{
		set_bool(&philo->philo_mutex, &philo->is_full, true);
	}

	precise_usleep(philo->data->time_to_eat, philo->data);

	// Release forks after this
}

/*
	0- wait all philos, start synch
	1- infinite loop philo
*/
void	*dinner_simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	wait_all_threads(philo->data);
	// set time last meal
	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILLISECOND));
	// synchro with monitor
	// increase a data variable counter, with all threads running
	increase_long(&philo->data->data_mutex, &philo->data->threads_running_nbr);
	// set last meal time
	while (!simulation_finished(philo->data))
	{
		// 1- philo check am i full?
		if (simulation_finished(philo->data))
			break ;
		if (get_bool(&philo->philo_mutex, &philo->is_full)) // TODO thread safe? // if (philo->is_full)
			break ;
		// 2- eat
		eat(philo);
		// 3- sleep -> write_status & precise usleep (original one isnt)
		write_status(SLEEPING, philo, DEBUG_MODE);
		precise_usleep(philo->data->time_to_sleep, philo->data);
		// 4- thinking
		thinking(philo);
		usleep(100);
	}
	return (NULL);
} // FIRST

// void	*dinner_simulation(void *data)
// {
// 	t_philo	*philo;

// 	philo = (t_philo *)data;
// 	if (philo->id % 2 == 0)
// 		usleep(1000);
// 	while (true)
// 	{
// 		if (simulation_finished(philo->data))
// 			break;
// 		if (get_bool(&philo->philo_mutex, &philo->is_full))
// 			break;
// 		eat(philo);
// 		write_status(SLEEPING, philo, DEBUG_MODE);
// 		precise_usleep(philo->data->time_to_sleep, philo->data);
// 		thinking(philo);
// 	}
// 	return (NULL);
// }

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

	i = 0;
	if (data->num_limit_meals == 0)
		return ;
	else if (data->num_philos == 1)
		safe_thread_handle(&data->philos[0].thread_id, lone_philo, &data->philos[0], CREATE);//TODO
	else
	{
		while (i < data->num_philos)
		{
			safe_thread_handle(&data->philos[i].thread_id, dinner_simulation, 
				&data->philos[i], CREATE);
			printf("Philosopher %d thread started\n", i + 1);
			i++;
		}
	}
	// monitor
	safe_thread_handle(&data->monitor, monitor_dinner, data, CREATE); //TODO
	// printf("Philosopher %d thread started\n", i + 1);
	// now all threads are ready !
	// printf("All threads launched, setting start flag\n");
	// start of simulation !
	data->start_sim_time = gettime(MILLISECOND);
	set_bool(&data->data_mutex, &data->all_threads_ready, true);
	// wait for everyone
	i = 0;
	while (i < data->num_philos)
	{
		safe_thread_handle(&data->philos[i].thread_id, NULL, NULL, JOIN);
		i++;
	}
	// printf("All philosopher threads have been joined.\n");
	// If we manage to reach this line, all philos are FULL!
	set_bool(&data->data_mutex, &data->end_simulation, true);
	safe_thread_handle(&data->monitor, NULL, NULL, JOIN);
}