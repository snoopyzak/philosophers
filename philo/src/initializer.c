/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initializer.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:53:52 by zaakrab           #+#    #+#             */
/*   Updated: 2025/07/05 19:53:53 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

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
		if (pthread_mutex_init(&data->philosophers[i].eaten_meals_count_lock,
				NULL))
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
