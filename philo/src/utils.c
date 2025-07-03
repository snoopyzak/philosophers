#include <philosophers.h>

void	ft_show_status(t_philo *philo, char const *message)
{
	t_data	*data;
	size_t	timestamp;

	data = philo->data;
	timestamp = ft_get_current_time() - data->time_stamps.time_start;
	pthread_mutex_lock(&data->status_lock);
	if (data->status == RUNNING)
	{
		pthread_mutex_lock(&data->print_lock);
		printf("%zu\t%i %s\n",
			timestamp,
			philo->id, message
			);
		pthread_mutex_unlock(&data->print_lock);
	}
	pthread_mutex_unlock(&data->status_lock);
}

size_t	ft_get_current_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

int	ft_atoi(char const *string)
{
	int	i;
	int	n;
	int	s;

	n = 0;
	i = 0;
	s = 1;
	while ((string[i] == 32) || (string[i] >= 9 && string[i] <= 13))
		i++;
	if (string[i] == '-')
	{
		s = -1;
		i++;
	}
	if (string[i] == '-' || string[i] == '+')
		i++;
	while (string[i] >= '0' && string[i] <= '9')
	{
		n = (n * 10) + (string[i] - '0');
		i++;
	}
	return (n * s);
}

bool	get_simulation_status(t_data *data) // check if sim is still ongoing or done
{
	pthread_mutex_lock(&data->status_lock);
	if (data->status == RUNNING)
	{
		pthread_mutex_unlock(&data->status_lock);
		return (true);
	}
	pthread_mutex_unlock(&data->status_lock);
	return (false);
}

bool	philo_checker(t_philo *philo) // check if max_meals were eaten already
{
	t_data	*data;
	bool	done_eating;

	data = philo->data;
	if (!get_simulation_status(philo->data))
		return (false);
	pthread_mutex_lock(&philo->emc_lock);
	done_eating = philo->eaten_meals_count > data->max_rounds;
	if (!(data->max_rounds > 0 && done_eating))
	{
		pthread_mutex_unlock(&philo->emc_lock);
		return (false);
	}
	pthread_mutex_unlock(&philo->emc_lock);
	return (true);
}
