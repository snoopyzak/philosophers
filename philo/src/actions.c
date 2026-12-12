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
	pthread_mutex_unlock(&data->meals_time_lock);
	ft_show_status(philo, "is eating");
	ft_sleep(data->time_stamps.time_eat);
	pthread_mutex_lock(&philo->eaten_meals_count_lock);
	philo->eaten_meals_count++;
	pthread_mutex_unlock(&philo->eaten_meals_count_lock);
	pthread_mutex_unlock(&philo->data->forks[philo->rfork]);
	pthread_mutex_unlock(&philo->data->forks[philo->lfork]);
}

// with an odd number of philosophers, thinking for (2 * eat - sleep)
// keeps a fair rotation so nobody keeps re-grabbing the forks first
void	on_hold(t_philo *philo)
{
	t_data	*data;
	size_t	think;

	data = philo->data;
	ft_show_status(philo, "is sleeping");
	ft_sleep(data->time_stamps.time_sleep);
	ft_show_status(philo, "is thinking");
	if (data->philo_count % 2 == 0)
		return ;
	think = 0;
	if (data->time_stamps.time_eat * 2 > data->time_stamps.time_sleep)
		think = data->time_stamps.time_eat * 2 - data->time_stamps.time_sleep;
	ft_sleep(think);
}
