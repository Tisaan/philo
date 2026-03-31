/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tseche <tseche@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 15:48:35 by tseche            #+#    #+#             */
/*   Updated: 2026/03/31 13:34:11 by tseche           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	release(t_philo *pl)
{
	if (pl->id % 2)
	{
		pthread_mutex_unlock(&pl->rt->philo[pl->id - 1]->forks);
		pthread_mutex_unlock(&pl->rt->philo[pl->id % pl->rt->nbpf]->forks);
	}
	else
	{
		pthread_mutex_unlock(&pl->rt->philo[pl->id % pl->rt->nbpf]->forks);
		pthread_mutex_unlock(&pl->rt->philo[pl->id - 1]->forks);
	}
}

void	eat(t_philo *pl)
{
	struct timeval	tv;

	if (pl->id % 2 == 0)
	{
		pthread_mutex_lock(&pl->rt->philo[pl->id % pl->rt->nbpf]->forks);
		display(pl->rt, pl->id, "has taken a fork");
		pthread_mutex_lock(&pl->rt->philo[pl->id - 1]->forks);
	}
	else
	{
		pthread_mutex_lock(&pl->rt->philo[pl->id - 1]->forks);
		display(pl->rt, pl->id, "has taken a fork");
		pthread_mutex_lock(&pl->rt->philo[pl->id % pl->rt->nbpf]->forks);
	}
	display(pl->rt, pl->id, "has taken a fork");
	display(pl->rt, pl->id, "is eating");
	gettimeofday(&tv, NULL);
	pthread_mutex_lock(&pl->rt->check);
	pl->nb_meal++;
	pl->last_meal = timediff(pl->rt, tv);
	pthread_mutex_unlock(&pl->rt->check);
	usleep(pl->rt->tte * 1000);
	release(pl);
	usleep(1000);
}

void	*routine(void *p)
{
	t_philo	*pl;

	pl = (t_philo *)p;
	if (pl->rt->nbpf == 1)
	{
		display(pl->rt, pl->id, "has taken a fork");
		usleep(pl->rt->ttd * 1000);
		return (NULL);
	}
	while (1)
	{
		pthread_mutex_lock(&pl->rt->check);
		if (pl->rt->dead == 1)
		{
			pthread_mutex_unlock(&pl->rt->check);
			break ;
		}
		pthread_mutex_unlock(&pl->rt->check);
		eat(pl);
		display(pl->rt, pl->id, "is sleeping");
		usleep(pl->rt->tts * 1000);
		display(pl->rt, pl->id, "is thinking");
	}
	return (NULL);
}

void	*monitor(void *r)
{
	t_routine	*rt;

	rt = (t_routine *)r;
	while (1)
	{
		pthread_mutex_lock(&rt->check);
		if (did_the_essence_fly_away(rt))
			break ;
		else if (must_ate(rt->nbe, rt))
			break ;
		pthread_mutex_unlock(&rt->check);
		usleep(1000);
	}
	pthread_mutex_unlock(&rt->check);
	return (NULL);
}
