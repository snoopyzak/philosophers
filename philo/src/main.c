/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:53:59 by zaakrab           #+#    #+#             */
/*   Updated: 2025/07/05 19:54:01 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	clean_up(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_count)
	{
		pthread_mutex_destroy(&data->forks[i]);
		pthread_mutex_destroy(&data->philosophers[i].eaten_meals_count_lock);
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
		return (ft_raise_error(ERR_BAD_ARGS, 1));
	if (init_data(&data, ac, av))
		return (1);
	init_philos(&data);
	init_mutexes(&data);
	run(&data);
	clean_up(&data);
}
