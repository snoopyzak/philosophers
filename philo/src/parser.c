/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmouhib <hmouhib@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 1970/01/01 01:00:00 by hmouhib           #+#    #+#             */
/*   Updated: 2024/08/26 05:13:27 by hmouhib          ###   ########.fr       */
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
