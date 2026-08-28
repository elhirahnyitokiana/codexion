/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   about_thread.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:30 by eralaima          #+#    #+#             */
/*   Updated: 2026/08/27 19:07:55 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void    init_mutex(t_param *param)
{
    int i;
    i = 0;
    while(i < param->number_coder)
    {
        pthread_mutex_init(&param->dongle[i].mutex, NULL);
        pthread_mutex_init(&param->coder[i].mutex_deadline, NULL);
        pthread_mutex_init(&param->coder[i].mutex_last_compile, NULL);
        pthread_mutex_init(&param->coder[i].mutex_deadline, NULL);
        pthread_mutex_init(&param->coder[i].mutex_is_finished, NULL);
        i++;
    }
    pthread_mutex_init(&param->queue->mutex, NULL);
    pthread_mutex_init(&param->heap->mutex, NULL);
    pthread_cond_init(&param->queue->cond, NULL);
    pthread_cond_init(&param->heap->cond, NULL);
}

void    destroy(t_param *param)
{
    pthread_mutex_destroy(&param->queue->mutex);
    pthread_mutex_destroy(&param->heap->mutex);
    pthread_cond_destroy(&param->queue->cond);
    pthread_cond_destroy(&param->heap->cond);
}

void    create_thread(t_param *param)
{
    int i;

    i = 0;
    while(i < param->number_coder)
    {
        pthread_create(&param->coder[i].thread_id, NULL, routine, &param->coder[i]);
        i++;
    }
}

void    join(t_param *param)
{
    int i;

    i = 0;
    while(i < param->number_coder)
    {
        pthread_join(param->coder[i].thread_id, NULL);
        i++;
    }
}
