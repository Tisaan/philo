/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tseche <tseche@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 15:52:34 by tseche            #+#    #+#             */
/*   Updated: 2026/03/30 18:17:16 by tseche           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	display(t_routine *rt, int j, char *mess)
{
	struct timeval	tv;

	pthread_mutex_lock(&rt->check);
	if (rt->dead == 1 && rt->nbpf != 1)
	{
		pthread_mutex_unlock(&rt->check);
		return ;
	}
	pthread_mutex_unlock(&rt->check);
	pthread_mutex_lock(&rt->io);
	gettimeofday(&tv, NULL);
	printf("|%d| %d %s\n", timediff(rt, tv), j, mess);
	pthread_mutex_unlock(&rt->io);
}

int	timediff(t_routine *rt, struct timeval tv2)
{
	__int64_t	dsec;
	__int64_t	dmill;

	dsec = tv2.tv_sec - rt->start.tv_sec;
	dmill = tv2.tv_usec - rt->start.tv_usec;
	return (dsec * 1000 + dmill / 1000);
}
