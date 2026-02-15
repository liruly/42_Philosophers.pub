/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   0_main.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 00:52:06 by ronda             #+#    #+#             */
/*   Updated: 2025/09/03 15:14:52 by ronda            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

static int	process_input(t_data *data, int argc, char **argv);
static int	validate_input(int argc, char **argv);
static bool	is_int_num(const char *nptr);
static void	terminate_philo(t_data *data);

int	main(int argc, char **argv)
{
	t_data	*data;

	data = xmalloc(sizeof(t_data));
	if (!data)
		return (FAILURE);
	if (process_input(data, argc, argv) == FAILURE)
	{
		free(data);
		return (FAILURE);
	}
	if (init_data(data) == FAILURE)
	{
		terminate_philo(data);
		return (FAILURE);
	}
	launch(data);
	terminate_philo(data);
	return (SUCCESS);
}

static int	process_input(t_data *data, int argc, char **argv)
{
	if (validate_input(argc, argv) == FAILURE)
		return (FAILURE);
	data->config.num_philo = ft_atoi(argv[1]);
	data->config.time_to_die = ft_atoi(argv[2]);
	data->config.time_to_eat = ft_atoi(argv[3]);
	data->config.time_to_sleep = ft_atoi(argv[4]);
	if (argc == 6)
		data->config.min_meal = ft_atoi(argv[5]);
	return (SUCCESS);
}

static int	validate_input(int argc, char **argv)
{
	if (argc < 5 || 6 < argc)
		return (write(STDERR_FILENO, "Error\n", 6), FAILURE);
	if (is_int_num(argv[1]) == false || ft_atoi(argv[1]) < 1)
		return (write(STDERR_FILENO, "Error\n", 6), FAILURE);
	if (is_int_num(argv[2]) == false || ft_atoi(argv[2]) < 0)
		return (write(STDERR_FILENO, "Error\n", 6), FAILURE);
	if (is_int_num(argv[3]) == false || ft_atoi(argv[3]) < 0)
		return (write(STDERR_FILENO, "Error\n", 6), FAILURE);
	if (is_int_num(argv[4]) == false || ft_atoi(argv[4]) < 0)
		return (write(STDERR_FILENO, "Error\n", 6), FAILURE);
	if (argc == 6 && (is_int_num(argv[5]) == false || ft_atoi(argv[5]) < 0))
	{
		if (ft_atoi(argv[5]) < 0)
			return (FAILURE);
	}
	return (SUCCESS);
}

static bool	is_int_num(const char *nptr)
{
	long	num;
	int		sign;
	size_t	i;

	sign = +1;
	num = 0;
	i = 0;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i++] == '-')
			sign *= -1;
	}
	while ('0' <= nptr[i] && nptr[i] <= '9')
	{
		num *= 10;
		num += nptr[i] - '0';
		if (sign == +1 && num > INT_MAX)
			return (false);
		if (sign == -1 && num > (long)-1 * INT_MIN)
			return (false);
		i++;
	}
	if (nptr[i] != '\0')
		return (false);
	return (true);
}

static void	terminate_philo(t_data *data)
{
	int	i;

	if (!data)
		return ;
	i = 0;
	if (data->forks)
	{
		while (i < data->config.num_philo)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
	}
	pthread_mutex_destroy(&data->msg_mutex);
	pthread_mutex_destroy(&data->end_mutex);
	pthread_mutex_destroy(&data->meal_mutex);
	free(data->philos);
	free(data);
}
