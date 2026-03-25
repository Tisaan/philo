/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tseche <tseche@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 15:52:23 by tseche            #+#    #+#             */
/*   Updated: 2026/03/16 15:52:24 by tseche           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

bool	did_the_essence_fly_away(t_routine *rt)
{
	struct timeval	tv;
	int				i;

	i = 0;
	while (rt->philo && rt->philo[i])
	{
		gettimeofday(&tv, NULL);
		printf("|%d| last:%ld, die:%d\n", timediff(rt->start, tv), rt->philo[i]->last_meal, rt->ttd);
		if (timediff(rt->start, tv) - rt->philo[i]->last_meal >= rt->ttd)
		{
			rt->dead = 1;
			display(rt, i, "is dead");
			return (true);
		}
		i++;
	}
	return (false);
}

bool	must_ate(int nbe, t_routine *rt)
{
	int	c;
	int	i;

	if (nbe == -1)
		return (false);
	i = 0;
	c = 0;
	while (rt->philo && rt->philo[i])
	{
		if (rt->philo[i]->nb_meal >= nbe)
			c++;
		i++;
	}
	if (c == rt->nbpf)
		return (true);
	return (false);
}
