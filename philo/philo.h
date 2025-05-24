#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/time.h> // gettimeofday
#include <limits.h>
#include <errno.h>
// write function macro
#define DEBUG_MODE	1

// philosopher states
typedef	enum	e_status
{
	EATING,
	SLEEPING,
	THINKING,
	TAKE_FIRST_FORK,
	TAKE_SECOND_FORK,
	DIED,
}	t_philo_status;

// OPCode for mutex | thread funcs
typedef enum	e_opcode
{
	LOCK,
	UNLOCK,
	INIT,
	DESTROY,
	CREATE,
	JOIN,
	DETACH,
}	t_opcode;

// codes for gettime
typedef	enum	e_time_code
{
	SECOND,
	MILLISECOND,
	MICROSECOND,
}	t_time_code;

typedef	pthread_mutex_t	t_mutex;

typedef struct s_data	t_data; // forward declaration for compiler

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
	t_fork				*first_fork;
	t_fork				*second_fork;
	pthread_t			thread_id; // a philo is a thread
	t_mutex				philo_mutex; // useful for races with the monitor
	t_data				*data; // pointer to the data container
}	t_philo;

struct s_data // table for all the data
{
	long		num_philos;
	long		time_to_die;
	long		time_to_eat;
	long		time_to_sleep;
	long		num_limit_meals; // [5] flag if -1
	long		start_sim_time; // time passed since the program started
	bool		end_simulation; // flag to stop the simulation if a philo dies or all are full
	bool		all_threads_ready; // synchro philos
	long		threads_running_nbr;
	pthread_t	monitor;
	t_mutex		data_mutex; // avoid races while reading from table (data)
	t_mutex		write_mutex;
	t_fork		*forks;
	t_philo		*philos;
};

void	write_status(t_philo_status status, t_philo *philo, bool debug);
void	error_exit(const char *error);
long	gettime(t_time_code time_code);
void	precise_usleep(long usec, t_data *data);
void	parse_input(t_data *data, char **av);
void	*safe_malloc(size_t bytes);
void	safe_mutex_handle(t_mutex *mutex, t_opcode opcode);
void	safe_thread_handle(pthread_t *thread, void *(*f)(void *), void *data, t_opcode opcode);
void	data_init(t_data *data);
// sync utils
void	wait_all_threads(t_data *data);
bool	all_threads_running(t_mutex *mutex, long *threads, long philo_nbr);
void	increase_long(t_mutex *mutex, long *value);
// setters and getters
void	set_bool(t_mutex *mutex, bool *dest, bool value);
bool	get_bool(t_mutex *mutex, bool *value);
void	set_long(t_mutex *mutex, long *dest, long value);
long	get_long(t_mutex *mutex, long *value);
bool	simulation_finished(t_data *data);
// simulation
void	*dinner_simulation(void *data);
void	dinner_start(t_data *data);
// monitor
void	*monitor_dinner(void *table);
// clean
void	clean(t_data *data);