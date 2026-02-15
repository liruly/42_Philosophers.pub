/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   3_philos.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 02:01:55 by ronda             #+#    #+#             */
/*   Updated: 2025/09/03 14:43:11 by ronda            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

void	philo_take_forks(t_philo *philo);
void	philo_eat(t_philo *philo);
void	philo_sleep(t_philo *philo);
void	philo_wait_time(t_philo *philo, long time);

void	*philo_routine(void *p)
{
	t_philo	*philo;

	philo = (t_philo *)p;
	if (philo->id % 2 == 1)
		usleep(philo->config.time_to_eat * 1000 / 2);
	while (get_end_status(philo->data) != SUCCESS)
	{
		philo_take_forks(philo);
		philo_eat(philo);
		philo_sleep(philo);
		if (get_end_status(philo->data) != SUCCESS)
			state_message(philo->id, msg_think, philo);
	}
	return (NULL);
}

void	philo_take_forks(t_philo *philo)
{
	if (get_end_status(philo->data) == SUCCESS)
		return ;
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		state_message(philo->id, msg_fork, philo);
		pthread_mutex_lock(philo->left_fork);
		state_message(philo->id, msg_fork, philo);
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		state_message(philo->id, msg_fork, philo);
		pthread_mutex_lock(philo->right_fork);
		state_message(philo->id, msg_fork, philo);
	}
}

void	philo_eat(t_philo *philo)
{
	if (get_end_status(philo->data) != SUCCESS)
	{
		pthread_mutex_lock(philo->meal_mutex);
		philo->meal_cnt++;
		philo->last_meal = get_ms();
		pthread_mutex_unlock(philo->meal_mutex);
		state_message(philo->id, msg_eat, philo);
		philo_wait_time(philo, philo->config.time_to_eat);
	}
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	philo_sleep(t_philo *philo)
{
	if (get_end_status(philo->data) == SUCCESS)
		return ;
	state_message(philo->id, msg_sleep, philo);
	philo_wait_time(philo, philo->config.time_to_sleep);
}

void	philo_wait_time(t_philo *philo, long time)
{
	long	start;
	long	now;
	long	last_meal_time;

	start = get_ms();
	while (1)
	{
		now = get_ms();
		pthread_mutex_lock(philo->meal_mutex);
		last_meal_time = philo->last_meal;
		pthread_mutex_unlock(philo->meal_mutex);
		if (now - last_meal_time >= philo->config.time_to_die)
		{
			state_message(philo->id, msg_die, philo);
			break ;
		}
		if (now - start >= time)
			break ;
		usleep(500);
	}
}
