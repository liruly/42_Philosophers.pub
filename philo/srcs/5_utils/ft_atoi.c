/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 01:39:53 by ronda             #+#    #+#             */
/*   Updated: 2025/09/03 01:45:42 by ronda            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/philo.h"

static int	ft_isspace(int c);
static int	ft_isdigit(int c);

int	ft_atoi(const char *nptr)
{
	long	n;
	int		sign;
	size_t	i;

	n = 0;
	sign = 1;
	i = 0;
	while (ft_isspace(nptr[i]))
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i] == '-')
			sign *= -1;
		i++;
	}
	while (ft_isdigit(nptr[i]))
	{
		if (sign == 1 && (LONG_MAX / 10 <= n && '8' <= nptr[i]))
			return ((int)LONG_MAX);
		if (sign == -1 && (LONG_MAX / 10 <= n && '9' <= nptr[i]))
			return ((int)LONG_MIN);
		n = n * 10 + (nptr[i] - '0');
		i++;
	}
	return ((int)(sign * n));
}

static int	ft_isspace(int c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f'
		|| c == '\r');
}

static int	ft_isdigit(int c)
{
	return ('0' <= c && c <= '9');
}
