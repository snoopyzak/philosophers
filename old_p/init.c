#include "philo.h"

/*  EVEN/ODD fork assignment  */
static void	assign_forks(t_philo *philo, t_fork *forks, int philo_position)
{
	int	philo_nbr;

	philo_nbr = philo->data->num_philos;
	philo->second_fork = &forks[philo_position];
	philo->first_fork = &forks[(philo_position + 1) % philo_nbr];
	if (philo->id % 2 == 0)
	{
		philo->first_fork = &forks[philo_position];
		philo->second_fork = &forks[(philo_position + 1) % philo_nbr];
	}
}

static void	philo_init(t_data *data)
{
	int	i;
	t_philo	*philo;

	i = -1;
	while (++i < data->num_philos)
	{
		philo = &data->philos[i];
		philo->id = i + 1;
		philo->is_full = false;
		philo->meals_count = 0;
		philo->data = data;
		safe_mutex_handle(&philo->philo_mutex, INIT);
		assign_forks(philo, data->forks, i); // i : position in the table
	}
}

void	data_init(t_data *data)
{
	int	i;

	i = -1;
	data->end_simulation = false;
	data->all_threads_ready = false;
	data->threads_running_nbr = 0;
	data->philos = safe_malloc(sizeof(t_philo) * data->num_philos);
	safe_mutex_handle(&data->data_mutex, INIT);
	safe_mutex_handle(&data->write_mutex, INIT);
	data->forks = safe_malloc(sizeof(t_fork) * data->num_philos);
	while (++i < data->num_philos)
	{
		safe_mutex_handle(&data->forks[i].fork, INIT);
		data->forks[i].fork_id = i;
	}
	philo_init(data);
}