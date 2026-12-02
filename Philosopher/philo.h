/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kai <kai@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/06 00:28:39 by kai               #+#    #+#             */
/*   Updated: 2026/10/29 20:50:30 by kai              ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>


// rules for the whole system.
// nb_philos    = how many philosophers entered
// time_to_die  = time taken till death 
// time_to_eat  = time it will take to sleep
// must_eat     = how many meals must be eaten no long math
// stopped      = holds yes or no (1 or 0)
// start_time   = mark start of the simulation (get time in ms) tv_sec and tv_usec
// 

typedef struct s_philos
{
    int             id;
    int             meal_eaten;
    long            last_meal:
    pthread_t       thread;
    pthread_mutex_t *left_fork;
    pthread_mutex_t *right_fork;
    t_data          *data;
} t_philos;

typedef struct s_data
{
    int             nb_philos;
    long            time_to_die;
    long            time_to_eat;
    long            time_to_sleep;
    int             must_eat;
    int             stopped;
    long            start_time;
    pthread_mutex_t *forks;
    pthread_mutex_t print_lock;
    pthread_mutex_t meal_lock;
    pthread_mutex_t stop_lock;
    t_philos         *philos;
    int             print_ready;
    int             meal_ready;
    int             stop_readyy;
} t_data;

#endif