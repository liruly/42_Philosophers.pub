/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   5_utils.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 00:56:50 by ronda             #+#    #+#             */
/*   Updated: 2025/09/03 14:37:46 by ronda            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

void	*xmalloc(size_t size)
{
	void			*ptr;
	size_t			i;
	unsigned char	*p;

	ptr = malloc(size);
	if (ptr == NULL)
		return (NULL);
	p = (unsigned char *)ptr;
	i = 0;
	while (i < size)
	{
		p[i] = 0;
		i++;
	}
	return (ptr);
}

long	get_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	state_message(int philo_id, t_msg_type msg_type, t_philo *philo)
{
	long	time;

	pthread_mutex_lock(philo->msg_mutex);
	if (get_end_status(philo->data) != SUCCESS && msg_type != msg_die)
	{
		time = (get_ms() - philo->start_time);
		if (msg_type == msg_fork)
			printf("%ld %d has taken a fork\n", time, philo_id);
		else if (msg_type == msg_eat)
			printf("%ld %d is eating\n", time, philo_id);
		else if (msg_type == msg_sleep)
			printf("%ld %d is sleeping\n", time, philo_id);
		else if (msg_type == msg_think)
			printf("%ld %d is thinking\n", time, philo_id);
	}
	else if (msg_type == msg_die)
	{
		if (get_end_status(philo->data) != SUCCESS)
		{
			time = (get_ms() - philo->start_time);
			printf("%ld %d died\n", time, philo_id);
			set_end_flag(philo->data);
		}
	}
	pthread_mutex_unlock(philo->msg_mutex);
}

int	get_end_status(t_data *data)
{
	bool	end;

	pthread_mutex_lock(&data->end_mutex);
	end = data->end;
	pthread_mutex_unlock(&data->end_mutex);
	if (end == true)
		return (SUCCESS);
	return (FAILURE);
}
