/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmouhib <hmouhib@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 1970/01/01 01:00:00 by hmouhib           #+#    #+#             */
/*   Updated: 2024/08/26 05:13:21 by hmouhib          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <types.h>
# include <sys/time.h>
# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <stdio.h>
# include <types.h>

/* ***** error messages ***** */

# define ERR_BAD_ARGS					"Wrong Arguments !.\n"
# define ERR_MALLOC_FAILURE				"Memory Allocation Failed !.\n"
# define ERR_BAD_TIME					"Invalid Time!.\n"
# define ERR_BAD_PHILN					"Invalid Amount of Philosophers!.\n"
# define ERR_BAD_MEALN					"Invalid Meal Count!.\n"
# define ERR_MUTEX_FAILURE				"Mutex Initialization Failed!.\n"
# define ERR_THREAD_CREATION_FAILURE	"Thread Creation Failed!.\n"

/* ********** utils ********* */

/**
 * @brief provides the current time in ms
 * @return the current time in ms
 */
size_t	ft_get_current_time(void);

/**
 * @brief recoded atoi
 * @param string the string to turn to int
 * @return <int> converted string
 */
int		ft_atoi(char const *string);

/**
 * @brief retrieves the current simulation status
 * @param data parsed data
 * @return true if the simulation is running
 */
bool	get_simulation_status(t_data *data);

/**
 * @brief performs a simple checklist on a philosopher
 * @param philo the philosopher object
 * @return false if the simulation is stopped
 * or if a philosopher isn't done eating
 * true otherwise !
 */
bool	philo_checker(t_philo *philo);

/**
 * @brief prints the simulation status (logger)
 * @param philo the philosopher object
 * @param message the message to print !
 */
void	ft_show_status(
			t_philo *philo,
			char const *message
			);

/* ********** parser ********** */

/**
 * @brief parses data from the argv and fills it into data
 * @param data storing data struct
 * @param ac args count
 * @param av args values
 * @return 0 if parsing went success n otherwise
 */
int		init_data(t_data *data, int ac, char **av);

/* ******* initializer ******* */

/**
 *  @brief init's each philosopher with it's own values
 *  @param data struct stores parsed data
 */
void	init_philos(t_data *data);

/**
 *  @brief init's mutexes
 *  @param data struct stores parsed data
 */
void	init_mutexes(t_data *data);

/* ********** actions ********** */

void	on_ready(t_philo *philo);
void	on_eat(t_philo *philo);
void	on_hold(t_philo *philo);

/* ********** rountines ********** */

void	*rt_philosopher(void *ctx);
void	*rt_monitor(void *ctx);

#endif
