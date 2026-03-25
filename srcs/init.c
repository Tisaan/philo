/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tseche <tseche@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 15:37:06 by tseche            #+#    #+#             */
/*   Updated: 2026/03/25 16:00:34 by tseche           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	prima_impressio(t_routine *rt, int i)
{
	int	j;

	j = 0;
	while (j < i)
	{
		rt->philo[j] = malloc(sizeof(t_philo));
		if (!rt->philo[j])
		{
			clear(rt);
			return (false);
		}
		memset(rt->philo[j], 0, sizeof(t_philo));
		rt->philo[j]->id = j + 1;
		rt->philo[j]->last_meal = 0;
		rt->philo[j]->nb_meal = 0;
		rt->philo[j]->rt = rt;
		rt->philo[j]->forks = malloc(sizeof(pthread_mutex_t));
		if (!rt->philo[j]->forks)
		{
			clear(rt);
			return (false);
		}
		pthread_mutex_init(rt->philo[j]->forks, NULL);
		j++;
	}
	return (true);
}
