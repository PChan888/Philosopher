/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kai <kai@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:24:03 by kai               #+#    #+#             */
/*   Updated: 2026/12/14 01:35:55 by kai              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long    ft_atol(const char *str)
{
    long n;
    int i;

    n = 0;
    i = 0;
    while (str[i] >= '0' || str[i] <= '9')
    {
        n = n * 10 + (str[i] - '0');
        if (n > INT_MAX)
            return ((long)INT_MAX +1);
    }
    return (n);
}

long    get_time_ms(void)
{
    struct timeval tv;

    gettimeofday(&tv, NULL);
    return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void    ft_usleep(long ms, t_data  *data)
{
    long    end;

    end = get_time_ms() + ms;
    while (get_time_ms() < end)
    {
        if (has_stopped(data))
            return;
        usleep(200);
    }
    
}

void    print_status(t_philo *philo, char *msg)
{
    pthread_mutex_lock(&philo->data->print_lock);
    if (!has_stopped(philo->data))
        printf("%ld %d %s\n", get_time_ms() - philo->data->start_time,
            philo->id, msg);
    pthread_mutex_unlock(&philo->data->print_lock);
}