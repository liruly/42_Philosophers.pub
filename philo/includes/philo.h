/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 00:33:00 by ronda             #+#    #+#             */
/*   Updated: 2025/09/03 14:02:13 by ronda            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define SUCCESS 0
# define FAILURE 1

typedef struct s_config
{
	int					num_philo;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	int					min_meal;
}						t_config;

typedef struct s_data	t_data;

typedef struct s_philo
{
	t_data				*data;
	t_config			config;
	int					id;
	bool				*end;
	long				start_time;
	int					meal_cnt;
	int					*min_meal_cnt;
	long				last_meal;
	pthread_t			thread;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	pthread_mutex_t		*msg_mutex;
	pthread_mutex_t		*end_mutex;
	pthread_mutex_t		*meal_mutex;
}						t_philo;

typedef struct s_data
{
	t_config			config;
	long				start_time;
	bool				end;
	int					min_meal_cnt;
	t_philo				*philos;
	pthread_mutex_t		*forks;
	pthread_mutex_t		msg_mutex;
	pthread_mutex_t		end_mutex;
	pthread_mutex_t		meal_mutex;
	pthread_t			supervisor;
}						t_data;

typedef enum e_msg_type
{
	msg_fork,
	msg_eat,
	msg_sleep,
	msg_think,
	msg_die
}						t_msg_type;

int						init_data(t_data *data);

void					launch(t_data *data);

void					*philo_routine(void *p);
void					*sv_routine(void *p);

long					get_last_meal(t_data *data, int i);
int						get_meal_cnt(t_data *data, int i);
void					set_end_flag(t_data *data);

void					philo_take_forks(t_philo *philo);
void					philo_eat(t_philo *philo);
void					philo_sleep(t_philo *philo);
void					philo_wait_time(t_philo *philo, long time);

void					*xmalloc(size_t size);
long					get_ms(void);
void					state_message(int philo_id, t_msg_type msg_type,
							t_philo *philo);
int						get_end_status(t_data *data);

int						ft_atoi(const char *nptr);

#endif
