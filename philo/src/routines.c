/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmouhib <hmouhib@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 1970/01/01 01:00:00 by hmouhib           #+#    #+#             */
/*   Updated: 2024/08/28 20:04:51 by hmouhib          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

/**
 * @brief checks if the time to die is passed (reached)
 * @param philo philosopher object ~
 * @return true if time to die is reached
 */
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

/**
 * @brief loops for each philosopher
 * and checks-em out using `philo_checker`
 * @param data parsed data holder
 * @return false if some philosopher
 * reached max rounds !
 * true otherwise ~
 */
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

	data = philo->data;
	if (data->max_rounds > 0)
	{
		if (eaten_meals_checker(data))
		{
			pthread_mutex_lock(&data->status_lock);
			data->status = STOPPED;
			pthread_mutex_unlock(&data->status_lock);
		}
	}
	if (check_timespent(philo))
	{
		ft_show_status(philo, "\e[1;31mdied\e[0m");
		pthread_mutex_lock(&data->status_lock);
		data->status = STOPPED;
		pthread_mutex_unlock(&data->status_lock);
	}
}

void	*rt_philosopher(void *ctx)
{
	t_philo	*philo;
	t_data	*data;

	philo = (t_philo *)ctx;
	data = philo->data;
	if (philo->id % 2 == 0)
		usleep(100);
	while (true)
	{
		if (!get_simulation_status(data))
			break ;
		on_ready(philo);
		if (data->philo_count == 1)
			break ;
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
