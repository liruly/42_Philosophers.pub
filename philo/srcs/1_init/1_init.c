/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   1_init.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 01:00:38 by ronda             #+#    #+#             */
/*   Updated: 2025/09/03 14:01:15 by ronda            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

static int	init_philos(t_data *data);

int	init_data(t_data *data)
{
	int	i;

	data->forks = xmalloc(sizeof(pthread_mutex_t) * data->config.num_philo);
	if (!data->forks)
		return (FAILURE);
	i = 0;
	while (i < data->config.num_philo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (FAILURE);
		i++;
	}
	if (pthread_mutex_init(&data->msg_mutex, NULL) != 0)
		return (FAILURE);
	if (pthread_mutex_init(&data->end_mutex, NULL) != 0)
		return (FAILURE);
	if (pthread_mutex_init(&data->meal_mutex, NULL) != 0)
		return (FAILURE);
	data->start_time = get_ms();
	if (init_philos(data) == FAILURE)
		return (FAILURE);
	data->end = false;
	return (SUCCESS);
}

static int	init_philos(t_data *data)
{
	int	i;

	data->philos = xmalloc(sizeof(t_philo) * (data->config.num_philo));
	if (!data->philos)
		return (FAILURE);
	i = 0;
	while (i < data->config.num_philo)
	{
		data->philos[i].data = data;
		data->philos[i].config = data->config;
		data->philos[i].id = i + 1;
		data->philos[i].end = &data->end;
		data->philos[i].meal_cnt = 0;
		data->philos[i].min_meal_cnt = &data->min_meal_cnt;
		data->philos[i].last_meal = data->start_time;
		data->philos[i].start_time = data->start_time;
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1)
			% data->config.num_philo];
		data->philos[i].msg_mutex = &data->msg_mutex;
		data->philos[i].end_mutex = &data->end_mutex;
		data->philos[i].meal_mutex = &data->meal_mutex;
		i++;
	}
	return (SUCCESS);
}
