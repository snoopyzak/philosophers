/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:54:04 by zaakrab           #+#    #+#             */
/*   Updated: 2025/07/05 19:54:05 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	ft_atoi(char const *string)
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

static int	check_args(char **av)
{
	int	i;
	int	r;

	i = 1;
	while (av[i])
	{
		r = ft_atoi(av[i]);
		if (r <= 0)
		{
			if (i == 1)
				return (ft_raise_error(ERR_BAD_PHILN, 1));
			else if (i == 5)
				return (ft_raise_error(ERR_BAD_MEALN, 1));
			else
				return (ft_raise_error(ERR_BAD_TIME, 1));
		}
		i++;
	}
	return (0);
}

int	init_data(t_data *data, int ac, char **av)
{
	if (check_args(av))
		return (1);
	data->philo_count = ft_atoi(av[1]);
	if (ac == 6)
		data->max_rounds = ft_atoi(av[5]);
	else
		data->max_rounds = -1;
	data->time_stamps.time_start = ft_get_current_time();
	data->time_stamps.time_die = ft_atoi(av[2]);
	data->time_stamps.time_eat = ft_atoi(av[3]);
	data->time_stamps.time_sleep = ft_atoi(av[4]);
	data->status = STOPPED;
	data->forks = (pthread_mutex_t *)malloc(
			sizeof(pthread_mutex_t) * (data->philo_count));
	if (data->forks == NULL)
		return (ft_raise_error(ERR_MALLOC_FAILURE, 1));
	data->philosophers = (t_philo *)malloc(
			sizeof(t_philo) * data->philo_count);
	if (data->philosophers == NULL)
	{
		free(data->forks);
		return (ft_raise_error(ERR_MALLOC_FAILURE, 1));
	}
	return (0);
}
