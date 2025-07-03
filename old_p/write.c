#include "philo.h"

static void	write_status_debug(t_philo_status status, t_philo *philo, long elapsed)
{
	if (TAKE_FIRST_FORK == status && !simulation_finished(philo->data))
		printf("%-6ld %d has taken the first fork, fork n%d\n",
			elapsed, philo->id, philo->first_fork->fork_id);
	else if (TAKE_SECOND_FORK == status && !simulation_finished(philo->data))
		printf("%-6ld %d has taken the second fork, fork n%d\n",
			elapsed, philo->id, philo->second_fork->fork_id);
	else if (EATING == status && !simulation_finished(philo->data))
		printf("%-6ld %d is eating meal n%ld\n", elapsed, philo->id, philo->meals_count);
	else if (SLEEPING == status && !simulation_finished(philo->data))
		printf("%-6ld %d is sleeping\n", elapsed, philo->id);
	else if (THINKING == status && !simulation_finished(philo->data))
		printf("%-6ld %d is thinking\n", elapsed, philo->id);
	else if (DIED == status)
		printf("%-6ld %d has died\n", elapsed, philo->id);
}

/*
	[time_ms] [philo_id] [action]
	THIS HAS TO BE DONE THREAD SAFE
		write_mutex
*/
void	write_status(t_philo_status status, t_philo *philo, bool debug)
{
	long	elapsed;

	elapsed = gettime(MILLISECOND) - philo->data->start_sim_time;
	if (philo->is_full) // thread safe
		return ;
	safe_mutex_handle(&philo->data->write_mutex, LOCK);
	if (debug)
		write_status_debug(status, philo, elapsed);
	else
	{
		if ((TAKE_FIRST_FORK == status || TAKE_SECOND_FORK == status) 
			&& !simulation_finished(philo->data))
			printf("%-6ld %d has taken a fork\n", elapsed, philo->id);
		else if (EATING == status && !simulation_finished(philo->data))
			printf("%-6ld %d is eating\n", elapsed, philo->id);
		else if (SLEEPING == status && !simulation_finished(philo->data))
			printf("%-6ld %d is sleeping\n", elapsed, philo->id);
		else if (THINKING == status && !simulation_finished(philo->data))
			printf("%-6ld %d is thinking\n", elapsed, philo->id);
		else if (DIED == status)
			printf("%-6ld %d has died\n", elapsed, philo->id);
	}
	safe_mutex_handle(&philo->data->write_mutex, UNLOCK);
}