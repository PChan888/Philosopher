/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kai <kai@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 11:20:03 by kai               #+#    #+#             */
/*   Updated: 2026/12/14 18:48:01 by kai              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void *lone_philo(t_philo *philo)
{
    pthread_mutex_lock(philo->left_fork);
    print_status(philo, "has taken a fork");
    ft_usleep(philo->data->time_to_die + 10, philo->data);
    pthread_mutex_unlock(philo->left_fork);
    return (NULL);
}

static void take_forks(t_philo *philo)
{
    pthread_mutex_t *first;
    pthread_mutex_t *second;

    first = philo->left_fork;
    second = philo->right_fork;
    if (philo->id % 2 == 0)
    {
        first = philo->right_fork;
        second = philo->left_fork;
    }
    pthread_mutex_lock(first);
    print_status(philo, "has taken a fork");
	pthread_mutex_lock(second);
	print_status(philo, "has taken a fork");
}

static void eat_meal(t_philo *philo)
{
    pthread_mutex_lock(&philo->data->meal_lock);
    philo->last_meal = get_time_ms();
    philo->meals_eaten++;
    pthread_mutex_unlock(&philo->data->meal_lock);
    print_status(philo, "is eating");
	ft_usleep(philo->data->time_to_eat, philo->data);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->nb_philos == 1)
		return (lone_philo(philo));
	if (philo->id % 2 == 0)
		ft_usleep(philo->data->time_to_eat / 2, philo->data);
	while (!has_stopped(philo->data))
	{
		take_forks(philo);
		eat_meal(philo);
		if (has_stopped(philo->data))
			break ;
		print_status(philo, "is sleeping");
		ft_usleep(philo->data->time_to_sleep, philo->data);
		print_status(philo, "is thinking");
	}
	return (NULL);
}