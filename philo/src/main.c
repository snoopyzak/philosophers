/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmouhib <hmouhib@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 1970/01/01 01:00:00 by hmouhib           #+#    #+#             */
/*   Updated: 2024/08/26 05:13:25 by hmouhib          ###   ########.fr       */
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

/**
 * @brief cleans up everything
 * frees up every malloced memory
 * destroys every initialized mutex !
 * @param data parsed data !
 */
static void	clean_up(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		pthread_mutex_destroy(&data->forks[i]);
		pthread_mutex_destroy(&data->philosophers[i].emc_lock);
		i++;
	}
	pthread_mutex_destroy(&data->status_lock);
	pthread_mutex_destroy(&data->print_lock);
	pthread_mutex_destroy(&data->meals_time_lock);
	free(data->forks);
	free(data->philosophers);
}

static int	run(t_data *data)
{
	int			i;
	pthread_t	monitor_thread;

	data->status = RUNNING;
	if (pthread_create(&monitor_thread, NULL, &rt_monitor, data))
		return (ft_raise_error(ERR_THREAD_CREATION_FAILURE, 1));
	i = 0;
	while (i < data->philo_count)
	{
		if (pthread_create(
				&data->philosophers[i].thread, NULL,
				&rt_philosopher, &data->philosophers[i]
			))
			return (ft_raise_error(ERR_THREAD_CREATION_FAILURE, 1));
		i++;
	}
	pthread_join(monitor_thread, NULL);
	i = 0;
	while (i < data->philo_count)
		pthread_join(data->philosophers[i++].thread, NULL);
	return (0);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac < 5 || ac > 6)
		return (ft_raise_error(
				ERR_BAD_ARGS, 1));
	if (init_data(&data, ac, av))
		return (1);
	init_philos(&data);
	init_mutexes(&data);
	run(&data);
	clean_up(&data);
}
