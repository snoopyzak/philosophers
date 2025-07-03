/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmouhib <hmouhib@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 1970/01/01 01:00:00 by hmouhib           #+#    #+#             */
/*   Updated: 2024/08/26 05:14:09 by hmouhib          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <pthread.h>
# include <stddef.h>

typedef struct s_philo	t_philo;

/// @brief simulation status (stopped/running)
typedef enum e_status
{
	STOPPED,
	RUNNING
}	t_status;

/// @brief timestamps | provided time to (eat, sleep, die)
typedef struct s_ptimes
{
	size_t			time_start;
	size_t			time_eat;
	size_t			time_die;
	size_t			time_sleep;
}	t_ptimes;

/// @brief parsed data holder
typedef struct s_data
{
	int				philo_count;
	int				max_rounds;
	t_ptimes		time_stamps;
	t_status		status;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	status_lock;
	pthread_mutex_t	meals_time_lock;
	pthread_mutex_t	*forks;
	t_philo			*philosophers;
}	t_data;

/// @brief represent's a philosopher object
struct s_philo
{
	int				id;
	int				rfork;
	int				lfork;
	int				eaten_meals_count;
	size_t			meal_timestamp;
	pthread_t		thread;
	pthread_mutex_t	emc_lock;
	t_data			*data;
};

#endif
