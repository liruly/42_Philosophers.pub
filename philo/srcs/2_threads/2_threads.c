/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2_threads.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 01:51:15 by ronda             #+#    #+#             */
/*   Updated: 2025/09/03 15:49:56 by ronda            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

static void	*single_philo(void *p);

void	launch(t_data *data)
{
	int	i;

	if (data->config.num_philo == 1)
	{
		pthread_create(&data->philos[0].thread, NULL, single_philo,
			&data->philos[0]);
		pthread_join(data->philos[0].thread, NULL);
		return ;
	}
	i = 0;
	while (i < data->config.num_philo)
	{
		pthread_create(&data->philos[i].thread, NULL, philo_routine,
			&data->philos[i]);
		i++;
	}
	pthread_create(&data->supervisor, NULL, sv_routine, data);
	i = 0;
	while (i < data->config.num_philo)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
	pthread_join(data->supervisor, NULL);
}

static void	*single_philo(void *p)
{
	t_philo	*philo;

	philo = (t_philo *)p;
	state_message(1, msg_fork, philo);
	philo_wait_time(philo, philo->config.time_to_die);
	state_message(1, msg_die, philo);
	return (NULL);
}
