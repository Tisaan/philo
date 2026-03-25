/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tseche <tseche@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 19:07:04 by tseche            #+#    #+#             */
/*   Updated: 2026/03/25 16:22:13 by tseche           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	parse_arg(char *s, int z)
{
	int	i;

	i = 0;
	if (s[i] == '-')
	{
		printf("the argument [%d] is negative\n", z);
		return (0);
	}
	else if (s[i] == '+')
		i++;
	while (s[i] >= '0' && s[i] <= '9')
		i++;
	if (s[i])
	{
		printf("the argument [%d] contains non-numeric"
			" character at position [%d]", z, i);
		return (0);
	}
	return (1);
}

int	safe_atoi(char *s, int z)
{
	long	nb;

	nb = 0;
	while (s && *s && (*s >= '0' && *s <= '9'))
	{
		nb *= 10;
		nb += (*s - '0');
		if (nb >= INT_MAX || nb <= INT_MIN)
		{
			printf("the argument [%d] overflow an int\n", z);
			return (-1);
		}
		s++;
	}
	return (nb);
}

int	parse_args(char **av, t_routine *rt)
{
	long	nb;
	int		i;

	i = 0;
	while (av[++i])
	{
		if (parse_arg(av[i], i) == 0)
			return (false);
		nb = safe_atoi(av[i], i);
		if (nb == -1)
			return (false);
		if (i == 1)
			rt->nbpf = atoi(av[1]);
		else if (i == 2)
			rt->ttd = atoi(av[2]);
		else if (i == 3)
			rt->tte = atoi(av[3]);
		else if (i == 4)
			rt->tts = atoi(av[4]);
		else if (i == 5)
			rt->nbe = atoi(av[5]);
	}
	if (i == 4)
		rt->nbe = -1;
	return (true);
}
