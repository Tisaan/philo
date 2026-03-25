/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tseche <tseche@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 19:07:09 by tseche            #+#    #+#             */
/*   Updated: 2026/03/25 18:47:00 by tseche           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	clear(t_routine *rt)
{
	int	i;

	i = 0;
	while (i < rt->nbpf && rt->philo[i])
	{
		if (rt->philo[i]->forks)
		{
			pthread_mutex_destroy(rt->philo[i]->forks);
			free(rt->philo[i]->forks);
		}
		free(rt->philo[i++]);
	}
	free(rt->philo);
	pthread_mutex_destroy(rt->io);
	pthread_mutex_destroy(rt->check);
	free(rt->io);
	free(rt->check);
	free(rt);
}

int	start_thread(t_routine *rt)
{
	int	i;
	int	check;

	i = 0;
	while (i < rt->nbpf)
	{
		check = pthread_create(&rt->philo[i]->thread, NULL, routine, rt->philo[i]);
		if (check != 0)
			return (0);
		if (i % 2 == 1)
			usleep(50);
		i++;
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
	int				res;
	struct timeval	tv;

	rt->philo = malloc(sizeof(t_philo) * (rt->nbpf + 1));
	if (!rt->philo)
		return (false);
	memset(rt->philo, 0, sizeof(t_philo) * (rt->nbpf + 1));
	rt->check = malloc(sizeof(pthread_mutex_t));
	rt->io = malloc(sizeof(pthread_mutex_t));
	if (!rt->check || !rt->io)
	{
		clear(rt);
		return (false);
	}
	gettimeofday(&tv, NULL);
	rt->start = tv;
	rt->dead = 0;
	pthread_mutex_init(rt->io, NULL);
	pthread_mutex_init(rt->check, NULL);
	res = prima_impressio(rt, rt->nbpf);
	return (res);
}

int	main(int ac, char **av)
{
	t_routine	*rt;
	pthread_t	moni;

	if (ac != 5 && ac != 6)
	{
		printf("./philo [nb_philo] [time_to_die]"
			"[time_to_eat] [time_to_sleep] ?[nb_meals]\n");
		return (1);
	}
	rt = malloc(sizeof(t_routine));
	memset(rt, 0, sizeof(t_routine));
	if (parse_args(av, rt) == false)
		return (1);
	if (!esse_est_percipi_aut_percipere(rt))
		return (1);
	start_thread(rt);
	pthread_create(&moni, NULL, monitor, rt);
	pthread_join(moni, NULL);
	join(rt);
	clear(rt);
	return (0);
}
