/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kai <kai@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:38:37 by kai               #+#    #+#             */
/*   Updated: 2026/12/10 17:48:44 by kai              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// Name function
// what needs to be returned? int as yes(1) and no(0)
// we are  taking in the info to set up forks
// the forks are a mutex so i need malloc to set it up
// I'll also need an variable to iterate through against the nb of philos
// k

static int	init_forks(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->nb_philos);
	if (!data->forks)
		return (0);
	i = 0;
	while (i < data->nb_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&data->forks[i]);
			free(data->forks);
			data->forks = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}

static int	init_philos(t_data *data)
{
	int	i;

	data->philo = malloc(sizeof(t_philo) * data->nb_philos);
	if (!data->philo)
		return (0);
	i = 0;
	while (i < data->nb_philos)
	{
		data->philo[i].id = i + 1;
		data->philo[i].meals_eaten = 0;
		data->philo[i].last_meal = 0;
		data->philo[i].left_fork = &data->forks[i];
		data->philo[i].right_fork = &data->forks[(i+1) % data->nb_philos];
		data->philo[i].data = data;
		i++;
	}
	return (1);
}

void    free_forks(t_data *data)
{
    int i;

    if (data->forks)
    {
        i = 0;
        while(i < data->nb_philos)
        {
            pthread_mutex_destroy(&data->forks[i]);
            i++;
        }
        free(data->forks);
    }
}

int init_data(t_data * data, int argc, char **argv)
{
	data->nb_philos = (int)ft_atol(argv[1]);
	data->time_to_die = ft_atol(argv[2]);
	data->time_to_eat = ft_atol(argv[3]);
	data->time_to_sleep = ft_atol(argv[4]);
	data->must_eat = -1;
	if (argc == 6)
		data->must_eat = (int)ft_atol(argv[5]);
	data->stopped = 0;
	data->philo = NULL;
	data->print_ready = (pthread_mutex_init(&data->print_lock, NULL) == 0);
	data->meal_ready = (pthread_mutex_init(&data->meal_lock, NULL) == 0);
	data->stop_ready = (pthread_mutex_init(&data->stop_lock, NULL) == 0);
	if(!init_forks(data) || !init_philos(data))
	{
		free_data(data);
		return(0);
	}
	return(1);
}

void	free_data(t_data	*data)
{
	if(data->print_ready)
		pthread_mutex_destroy(&data->print_lock);
	if(data->meal_ready)
		pthread_mutex_destroy(&data->meal_lock);
	if(data->stop_ready)
		pthread_mutex_destroy(&data->stop_lock);
	free_forks(data);
	free(data->philo);
}

