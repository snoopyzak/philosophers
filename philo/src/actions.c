/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:53:48 by zaakrab           #+#    #+#             */
/*   Updated: 2025/07/05 19:53:49 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

// param: time to sleep
static void	ft_sleep(size_t duration)
{
	size_t	start_time;

	start_time = ft_get_current_time();
	while ((ft_get_current_time() - start_time) < duration)
		usleep(100);
}

void	on_ready(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(&data->forks[philo->rfork]);
	ft_show_status(philo, "has taken a fork");
	if (data->philo_count > 1)
	{
		pthread_mutex_lock(&data->forks[philo->lfork]);
		ft_show_status(philo, "has taken a fork");
	}
}

void	on_eat(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(&data->meals_time_lock);
	philo->meal_timestamp = ft_get_current_time();
	philo->eaten_meals_count++;
	pthread_mutex_unlock(&data->meals_time_lock);
	if (!philo_checker(philo))
		ft_show_status(philo, "is eating");
	ft_sleep(data->time_stamps.time_eat);
	pthread_mutex_unlock(&philo->data->forks[philo->rfork]);
	pthread_mutex_unlock(&philo->data->forks[philo->lfork]);
}

void	on_hold(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	if (!philo_checker(philo))
		ft_show_status(philo, "is sleeping");
	ft_sleep(data->time_stamps.time_sleep);
	if (!philo_checker(philo))
		ft_show_status(philo, "is thinking");
}
