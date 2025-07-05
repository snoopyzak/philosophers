/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:53:37 by zaakrab           #+#    #+#             */
/*   Updated: 2025/07/05 19:53:38 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <sys/time.h>
# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <stdio.h>
# include "types.h"

/* ***** error messages ***** */

# define ERR_BAD_ARGS					"Wrong Arguments!.\n"
# define ERR_MALLOC_FAILURE				"Memory Allocation Failed!.\n"
# define ERR_BAD_TIME					"Invalid Time!.\n"
# define ERR_BAD_PHILN					"Invalid Amount of Philosophers!.\n"
# define ERR_BAD_MEALN					"Invalid Meal Count!.\n"
# define ERR_MUTEX_FAILURE				"Mutex Initialization Failed!.\n"
# define ERR_THREAD_CREATION_FAILURE	"Thread Creation Failed!.\n"

/* ********** utils ********* */

// get the current time in ms
size_t	ft_get_current_time(void);
// int		ft_atoi(char const *string);
// return true if the simulation is running
bool	get_simulation_status(t_data *data);
int		ft_raise_error(char const *error_message, int exit_code);

/**
 * @return false if the simulation is stopped
 * or if a philosopher isn't done eating
 * true otherwise !
 */
bool	philo_checker(t_philo *philo);
void	ft_show_status(t_philo *philo, char const *message);

/* ********** parser ********** */

// return 0 if parsing went success n otherwise
int		init_data(t_data *data, int ac, char **av);

/* ******* initializer ******* */

void	init_philos(t_data *data);
void	init_mutexes(t_data *data);

/* ********** actions ********** */

void	on_ready(t_philo *philo);
void	on_eat(t_philo *philo);
void	on_hold(t_philo *philo);

/* ********** rountines ********** */

void	*rt_philosopher(void *ctx);
void	*rt_monitor(void *ctx);

#endif
