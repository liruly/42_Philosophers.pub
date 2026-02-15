/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   supervisor_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 14:00:17 by ronda             #+#    #+#             */
/*   Updated: 2025/09/03 14:18:17 by ronda            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

long	get_last_meal(t_data *data, int i);
int		get_meal_cnt(t_data *data, int i);
void	set_end_flag(t_data *data);

long	get_last_meal(t_data *data, int i)
{
	long	last_meal;

	pthread_mutex_lock(data->philos[i].meal_mutex);
	last_meal = data->philos[i].last_meal;
	pthread_mutex_unlock(data->philos[i].meal_mutex);
	return (last_meal);
}

int	get_meal_cnt(t_data *data, int i)
{
	int	meal_cnt;

	pthread_mutex_lock(data->philos[i].meal_mutex);
	meal_cnt = data->philos[i].meal_cnt;
	pthread_mutex_unlock(data->philos[i].meal_mutex);
	return (meal_cnt);
}

void	set_end_flag(t_data *data)
{
	pthread_mutex_lock(&data->end_mutex);
	data->end = true;
	pthread_mutex_unlock(&data->end_mutex);
}
