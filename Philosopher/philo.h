/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kai <kai@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/06 00:28:39 by kai               #+#    #+#             */
/*   Updated: 2026/12/14 18:46:14 by kai              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <limits.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>

// Forward Dec
// rules for the whole system.
// nb_philos    = how many philosophers entered
// time_to_die  = time taken till death
// time_to_eat  = time it will take to sleep
// must_eat     = how many meals must be eaten no long math
// stopped      = holds yes or no (1 or 0)
// start_time   = mark start of the simulation
// (get time in ms) tv_sec and tv_usec
//

typedef struct s_data	t_data;
typedef struct s_philo
{
	int					id;
	int					meals_eaten;
	long				last_meal;
	pthread_t			thread;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	t_data				*data;
}	t_philo;

struct					s_data
{
	int					nb_philos;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	int					must_eat;
	int					stopped;
	long				start_time;
	pthread_mutex_t		*forks;
	pthread_mutex_t		print_lock;
	pthread_mutex_t		meal_lock;
	pthread_mutex_t		stop_lock;
	t_philo				*philo;
	int					print_ready;
	int					meal_ready;
	int					stop_ready;
};

/*init.c*/
int			init_data(t_data *data, int argc, char **argv);
void		free_data(t_data *data);

/*routine.c*/
void		*routine(void *arg);

/*monitor.c*/
void		monitor(t_data *data);
int			has_stopped(t_data *data);
void		set_stop(t_data *data);

/*utils.c*/
long		ft_atol(const char *str);
long		get_time_ms(void);
void		ft_usleep(long ms, t_data *data);
void		print_status(t_philo *philo, char *msg);

#endif
