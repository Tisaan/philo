/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tseche <tseche@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 19:07:09 by tseche            #+#    #+#             */
/*   Updated: 2026/03/31 16:40:02 by tseche           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	clear(t_routine *rt, int p)
{
	int	i;

	i = 0;
	if (!p)
	{
		while (i < rt->nbpf && rt->philo[i])
		{
			if (rt->philo[i]->forks.__align)
				pthread_mutex_destroy(&rt->philo[i]->forks);
			free(rt->philo[i++]);
		}
	}
	free(rt->philo);
	pthread_mutex_destroy(&rt->io);
	pthread_mutex_destroy(&rt->check);
	free(rt);
}

int	start_thread(t_routine *rt)
{
	int	i;
	int	check;

	i = 0;
	while (i < rt->nbpf)
	{
		check = pthread_create(&rt->philo[i]->thread, NULL, routine,
				rt->philo[i]);
		if (check != 0)
			return (0);
		i += 2;
	}
	usleep(50);
	i = 1;
	while (i < rt->nbpf)
	{
		check = pthread_create(&rt->philo[i]->thread, NULL, routine,
				rt->philo[i]);
		if (check != 0)
			return (0);
		i += 2;
	}
	return (1);
}

void	join(t_routine *rt)
{
	int	i;

	i = 0;
	while (rt->philo && rt->philo[i] && rt->philo[i]->thread)
		pthread_join(rt->philo[i++]->thread, NULL);
}

bool	esse_est_percipi_aut_percipere(t_routine *rt)
{
	int	res;

	rt->philo = malloc(sizeof(t_philo) * (rt->nbpf + 1));
	if (!rt->philo)
		return (false);
	memset(rt->philo, 0, sizeof(t_philo) * (rt->nbpf + 1));
	rt->dead = 0;
	pthread_mutex_init(&rt->io, NULL);
	pthread_mutex_init(&rt->check, NULL);
	res = prima_impressio(rt, rt->nbpf);
	return (res);
}

int	main(int ac, char **av)
{
	t_routine		*rt;
	pthread_t		moni;
	struct timeval	tv;

	if (ac != 5 && ac != 6)
		printf(ERROR);
	if (ac != 5 && ac != 6)
		return (1);
	rt = malloc(sizeof(t_routine));
	memset(rt, 0, sizeof(t_routine));
	if (parse_args(av, rt) == false)
	{
		clear(rt, 1);
		return (1);
	}
	if (!esse_est_percipi_aut_percipere(rt))
		return (1);
	gettimeofday(&tv, NULL);
	rt->start = tv;
	start_thread(rt);
	pthread_create(&moni, NULL, monitor, rt);
	pthread_join(moni, NULL);
	join(rt);
	clear(rt, 0);
	return (0);
}
