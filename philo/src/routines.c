/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:54:08 by zaakrab           #+#    #+#             */
/*   Updated: 2025/07/05 19:54:09 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static bool	check_timespent(t_philo *philo)
{
	t_data	*data;
	size_t	passed_time;

	data = philo->data;
	pthread_mutex_lock(&data->meals_time_lock);
	passed_time = ft_get_current_time() - philo->meal_timestamp;
	if (passed_time > data->time_stamps.time_die)
	{
		pthread_mutex_unlock(&data->meals_time_lock);
		return (true);
	}
	pthread_mutex_unlock(&data->meals_time_lock);
	return (false);
}

static bool	eaten_meals_checker(t_data *data)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&data->meals_time_lock);
	while (i < data->philo_count)
	{
		if (!philo_checker(&data->philosophers[i]))
		{
			pthread_mutex_unlock(&data->meals_time_lock);
			return (false);
		}
		i++;
	}
	pthread_mutex_unlock(&data->meals_time_lock);
	return (true);
}

static void	monitor_checker(t_philo *philo)
{
	t_data	*data;
	size_t	now;

	data = philo->data;
	if (data->max_rounds > 0 && eaten_meals_checker(data))
	{
		pthread_mutex_lock(&data->status_lock);
		data->status = STOPPED;
		pthread_mutex_unlock(&data->status_lock);
	}
	if (!check_timespent(philo))
		return ;
	now = ft_get_current_time() - data->time_stamps.time_start;
	pthread_mutex_lock(&data->status_lock);
	if (data->status == RUNNING)
	{
		pthread_mutex_lock(&data->print_lock);
		printf("%zu\t%i \e[1;31mdied\e[0m\n", now, philo->id);
		pthread_mutex_unlock(&data->print_lock);
	}
	data->status = STOPPED;
	pthread_mutex_unlock(&data->status_lock);
}

void	*rt_philosopher(void *ctx)
{
	t_philo	*philo;
	t_data	*data;

	philo = (t_philo *)ctx;
	data = philo->data;
	if (philo->id % 2 == 0)
		usleep(data->time_stamps.time_eat * 500);
	while (true)
	{
		if (!get_simulation_status(data))
			break ;
		on_ready(philo);
		if (data->philo_count == 1)
		{
			pthread_mutex_unlock(&data->forks[philo->rfork]);
			break ;
		}
		on_eat(philo);
		on_hold(philo);
	}
	return (NULL);
}

void	*rt_monitor(void *ctx)
{
	t_data	*data;
	int		i;

	data = (t_data *)ctx;
	while (true)
	{
		i = 0;
		if (!get_simulation_status(data))
			break ;
		while (i < data->philo_count)
			monitor_checker(&data->philosophers[i++]);
		usleep(100);
	}
	return (NULL);
}
