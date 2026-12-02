/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads4_malloc.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kai <kai@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/20 01:09:46 by kai               #+#    #+#             */
/*   Updated: 2026/09/20 03:09:42 by kai              ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// assigning a malloc'd int to each thread id.
void *thread(void *arg)
{
    int *id;
    int i;

    id = (int *)arg;
    i = 0;
    while (i < 5)
    {
        printf("i am thread %d\n", *id);
        i++;
    }
    return(NULL);
}

int main (void)
{
    int n;
    int i;
    pthread_t *t;
    int *id;
    
    n = 8;
    i = 0;
    t = malloc(sizeof(pthread_t) * n);
    if (!t)
        return(1);
    id = malloc(sizeof(int) * n);
    if (!id)
    {
        free(t);
        return(1);
    }
    
    while (i < n)
    {
        id[i] = i;
        pthread_create(&t[i], NULL, thread, &id[i]);
        i++;
    }
    
    i = 0;
    while( i < n)
    {
        pthread_join(t[i], NULL);
        i++;
    }
    free(t);
    free(id);
    return (0);
}