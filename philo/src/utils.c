/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:54:13 by zaakrab           #+#    #+#             */
/*   Updated: 2025/07/05 19:54:14 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	ft_raise_error(char const *error_message, int exit_code)
{
	int	len;

	len = 0;
	while (error_message[len])
		len++;
	write(2, "\e[1;31mError\e[1;0m ", 19);
	write(2, error_message, len);
	return (exit_code);
}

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

// check if sim is still ongoing or done
bool	get_simulation_status(t_data *data)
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
	pthread_mutex_lock(&philo->eaten_meals_count_lock);
	done_eating = philo->eaten_meals_count >= data->max_rounds;
	if (!(data->max_rounds > 0 && done_eating))
	{
		pthread_mutex_unlock(&philo->eaten_meals_count_lock);
		return (false);
	}
	pthread_mutex_unlock(&philo->eaten_meals_count_lock);
	return (true);
}
