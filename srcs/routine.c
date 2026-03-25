/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tseche <tseche@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 15:48:35 by tseche            #+#    #+#             */
/*   Updated: 2026/03/25 19:20:59 by tseche           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	eat(t_philo *pl)
{
	struct timeval	tv;

	if (pl->id % 2 == 0)
	{
		pthread_mutex_lock(pl->rt->philo[pl->id % pl->rt->nbpf]->forks);
		display(pl->rt, pl->id, "as taken a fork");
		pthread_mutex_lock(pl->rt->philo[pl->id - 1]->forks);
		display(pl->rt, pl->id, "as taken a fork");
	}
	else
	{
		pthread_mutex_lock(pl->rt->philo[pl->id - 1]->forks);
		display(pl->rt, pl->id, "as taken a fork");
		pthread_mutex_lock(pl->rt->philo[pl->id % pl->rt->nbpf]->forks);
		display(pl->rt, pl->id, "as taken a fork");
	}
	display(pl->rt, pl->id, "is eating");
	gettimeofday(&tv, NULL);
	pl->last_meal = timediff(pl->rt->start, tv);
	pl->nb_meal++;
	pthread_mutex_unlock(pl->rt->philo[pl->id - 1]->forks);
	pthread_mutex_unlock(pl->rt->philo[pl->id % pl->rt->nbpf]->forks);
}

void	*routine(void *p)
{
	t_philo	*pl;

	pl = (t_philo *)p;
	if (pl->rt->nbpf == 1)
	{
		display(pl->rt, pl->id, "has taken a fork");
		usleep(pl->rt->ttd * 1000);
		display(pl->rt, pl->id, "died");
		return (NULL);
	}
	while (1)
	{
		pthread_mutex_lock(pl->rt->check);
		if (pl->rt->dead == 1)
		{
			pthread_mutex_unlock(pl->rt->check);
			break ;
		}
		pthread_mutex_unlock(pl->rt->check);
		eat(pl);
		display(pl->rt, pl->id, "is sleeping");
		usleep(pl->rt->tts * 1000);
		display(pl->rt, pl->id, "is thinking");
		usleep(100);
	}
	return (NULL);
}

void	*monitor(void *r)
{
	t_routine	*rt;

	rt = (t_routine *)r;
	while (1)
	{
		pthread_mutex_lock(rt->check);
		if (did_the_essence_fly_away(rt))
		{
			pthread_mutex_unlock(rt->check);
			break ;
		}
		/*
		else if (must_ate(rt->nbe, rt))
		{
			pthread_mutex_unlock(rt->check);
			break ;
		}*/
		pthread_mutex_unlock(rt->check);
		usleep(1000);
	}
	return (NULL);
}
