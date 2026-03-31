/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tseche <tseche@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 18:05:00 by tseche            #+#    #+#             */
/*   Updated: 2026/03/31 16:40:21 by tseche           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <unistd.h>
# include <stdio.h>
# include <sys/time.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>
# include <stdbool.h>

# define ERROR "./philo [nb_philo] [ttd] [tte] [tts] ?[nb_eat]\n"

typedef struct s_philo
{
	int					id;//
	long				last_meal;//
	int					nb_meal;//
	pthread_t			thread;//
	struct s_routine	*rt;//
	pthread_mutex_t		forks;//
}				t_philo;

typedef struct s_routine
{
	pthread_mutex_t	io;
	pthread_mutex_t	check;
	t_philo			**philo;
	int				nbpf;// number of philo and fork
	int				ttd;// time to die
	int				tte;// time to eat
	int				tts;// time to sleep
	int				nbe;// number of time to eat
	int				dead;
	struct timeval	start;
}				t_routine;

int		parse_args(char **av, t_routine *rt);
int		prima_impressio(t_routine *rt, int i);
void	*monitor(void *rt);
bool	did_the_essence_fly_away(t_routine *rt);
void	display(t_routine *rt, int j, char *mess);
void	*routine(void *pl);
int		timediff(t_routine *rt, struct timeval tv2);
void	eat(t_philo *pl);
bool	must_ate(int nbe, t_routine *rt);
void	clear(t_routine *rt, int p);

#endif