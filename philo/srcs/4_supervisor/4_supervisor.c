/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   4_supervisor.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 02:25:04 by ronda             #+#    #+#             */
/*   Updated: 2025/09/03 14:22:03 by ronda            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

static void	check_starvation(t_data *data);
static void	check_all_fed(t_data *data);
static void	die_to_starvation(t_data *data, int i);
long		get_last_meal(t_data *data, int i);
int			get_meal_cnt(t_data *data, int i);

void	*sv_routine(void *p)
{
	t_data	*data;

	data = (t_data *)p;
	while (get_end_status(data) != SUCCESS)
	{
		check_starvation(data);
		check_all_fed(data);
		usleep(500);
	}
	return (NULL);
}

static void	check_starvation(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->config.num_philo)
	{
		if (data->config.time_to_die < get_ms() - get_last_meal(data, i))
		{
			die_to_starvation(data, i);
			return ;
		}
		i++;
	}
}

static void	check_all_fed(t_data *data)
{
	int	i;
	int	fed_philos;

	if (data->config.min_meal == 0)
		return ;
	i = 0;
	fed_philos = 0;
	while (i < data->config.num_philo)
		if (get_meal_cnt(data, i++) >= data->config.min_meal)
			fed_philos++;
	if (fed_philos == data->config.num_philo)
		set_end_flag(data);
}

static void	die_to_starvation(t_data *data, int i)
{
	state_message(i + 1, msg_die, &data->philos[i]);
}
