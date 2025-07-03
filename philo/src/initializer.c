/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initializer.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmouhib <hmouhib@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 1970/01/01 01:00:00 by hmouhib           #+#    #+#             */
/*   Updated: 2024/08/28 20:06:42 by hmouhib          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

/**
 * @brief prints an error message
 * @param error_message the error message to print
 * @param exit_code the return code !
 * @return the exit_code !
 */
static int	ft_raise_error(
	char const *error_message,
	int exit_code
)
{
	int	l;

	l = 0;
	while (error_message[l])
		l++;
	write(2, "\e[1;31mError\e[1;0m ", 19);
	write(2, error_message, l);
	return (exit_code);
}

void	init_philos(t_data *data)
{
	int		i;
	t_philo	*current_philo;

	i = 0;
	while (i < data->philo_count)
	{
		current_philo = &data->philosophers[i];
		current_philo->id = i + 1;
		current_philo->lfork = i;
		current_philo->rfork = (i + 1) % data->philo_count;
		if (current_philo->id % 2 == 0)
		{
			current_philo->lfork = (i + 1) % data->philo_count;
			current_philo->rfork = i;
		}
		current_philo->eaten_meals_count = 0;
		current_philo->meal_timestamp = data->time_stamps.time_start;
		current_philo->data = data;
		i++;
	}
}

void	init_mutexes(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
			ft_raise_error(ERR_MUTEX_FAILURE, 1);
		if (pthread_mutex_init(&data->philosophers[i].emc_lock, NULL))
			ft_raise_error(ERR_MUTEX_FAILURE, 1);
		i++;
	}
	if (pthread_mutex_init(&data->print_lock, NULL))
		ft_raise_error(ERR_MUTEX_FAILURE, 1);
	if (pthread_mutex_init(&data->status_lock, NULL))
		ft_raise_error(ERR_MUTEX_FAILURE, 1);
	if (pthread_mutex_init(&data->meals_time_lock, NULL))
		ft_raise_error(ERR_MUTEX_FAILURE, 1);
}
