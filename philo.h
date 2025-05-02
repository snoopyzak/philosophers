#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/time.h> // gettimeofday
#include <limits.h>

typedef	pthread_mutex_t	t_mutex;

typedef struct s_data_container	t_data_container; // forward declaration for compiler

typedef struct s_fork
{
	t_mutex	fork;
	int		fork_id;
}	t_fork;

typedef struct s_philo
{
	int					id;
	long				meals_count;
	long				last_meal_time; // time passed since last meal
	bool				is_full;
	t_fork				*left_fork;
	t_fork				*right_fork;
	pthread_t			thread_id; // a philo is a thread
	t_data_container	*data; // pointer to the data container
}	t_philo;

struct s_data_container // table for all the data
{
	long	num_philos;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	long	num_limit_meals; // [5] flag if -1
	long	start_sim_time; // time passed since the program started
	bool	simulation_over; // flag to stop the simulation if a philo dies or all are full
	t_fork	*forks;
	t_philo	*philos;
};

void	error_exit(const char *error);