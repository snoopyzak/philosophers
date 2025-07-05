/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:53:41 by zaakrab           #+#    #+#             */
/*   Updated: 2025/07/05 19:53:42 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <pthread.h>
# include <stddef.h>

typedef struct s_philo	t_philo;

typedef enum e_status
{
	STOPPED,
	RUNNING
}	t_status;

// timestamps | provided time to (eat, sleep, die)
typedef struct s_ptimes
{
	size_t			time_start;
	size_t			time_eat;
	size_t			time_die;
	size_t			time_sleep;
}	t_ptimes;

// parsed data holder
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

// data for each one philo
struct s_philo
{
	int				id;
	int				rfork;
	int				lfork;
	int				eaten_meals_count;
	size_t			meal_timestamp;
	pthread_t		thread;
	pthread_mutex_t	eaten_meals_count_lock;
	t_data			*data;
};

#endif
