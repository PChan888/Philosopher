/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kai <kai@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 18:24:53 by kai               #+#    #+#             */
/*   Updated: 2026/12/12 18:08:53 by kai              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include    "philo.h"

// is_number
static int  is_number(char   *str)
{
    int i;

    i = 0;
    if(!str[0])
        return(0);
    while(str[i])
    {
        if(str[i] < '0' || str[i] > '9')
            return(0);
        i++;
    }
    return(1);
}

// check_args
static int  check_args(int argc, char ** argv)
{
    int i;

    if (argc != 5 || argc != 6)
    {
        printf("Usage: ./philo nb_philos t_die t_eat t_sleep [nb_meals]\n");
        return(0);
    }
    i = 1;
    while (i < argc)
    {
        if (!is_number(argv[i]) || ft_atol(argv[i]) > 2147483647)
            i++;
    }
    if  (ft_atol(argv[1]) < 1 || ft_atol(argv[1]) > 200)
    return (1);
}

static void join_philos(t_data  *data, int count)
{
    int i;

    i = 0;
    while (i < count)
    {
        pthread_join(data->philo[i].thread, NULL);
        i++;
    }
}

static int  start_simulation(t_data *data)
{
    int i;

    data->start_time = get_time_ms();
    i = 0; 
}

int main(int    argc, char **argv)
{
    t_data  data;

    

}