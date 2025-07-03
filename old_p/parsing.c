#include "philo.h"

static inline bool	is_space(char c)
{
	return ((c >= 9 && c <= 13) || c == 32);
}

static inline bool	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

static const char	*valid_input(const char *str)
{
	int			len; // len of str
	const char	*number;

	len = 0;
	while (is_space(*str))
		str++;
	if (*str == '+')
		str++;
	else if (*str == '-')
		error_exit("Feed me only positive values");
	if (!is_digit(*str))
		error_exit("Input is not a correct digit");
	number = str;
	while (is_digit(*str))
		len++;
	if (len > 10)
		error_exit("Value is too big, INT_MAX is the limit");
	return (number);
}

static long	ft_atol(const char *str)
{
	long	num;
	
	num = 0;
	str = valid_input(str);
	while (is_digit(*str))
		num = (num * 10) + (*str++ - '0');
	if (num > INT_MAX)
		error_exit("Value is too big, INT_MAX is the limit");
	return (num);
}

// check if actual numbers and not larger than int max, timestamps > 60ms
void	parse_input(t_data *data, char **av)
{
	// so these times are in miliseconds but the usleep func wants microseconds
	// we can do basic math to get microseconds to just *1000, notated as 1e3 in the scientific notation in C
	data->num_philos = ft_atol(av[1]);
	data->time_to_die = ft_atol(av[2]) * 1e3;
	data->time_to_eat = ft_atol(av[3]) * 1e3;
	data->time_to_sleep = ft_atol(av[4]) * 1e3;
	if (data->time_to_die < 6e4 || data->time_to_eat < 6e4 || data->time_to_sleep < 6e4)
		error_exit("Timestamps must be greater than 60ms");
	if (av[5])
		data->num_limit_meals = ft_atol(av[5]);
	else
		data->num_limit_meals = -1; // -1 means no limit
}