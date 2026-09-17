/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   about_burnout.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 21:33:16 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/15 06:53:01 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void stop_running(t_param *param)
{
    pthread_mutex_lock(&param->mutex_is_running);
    param->is_running = 0;
    pthread_mutex_unlock(&param->mutex_is_running);
    pthread_mutex_lock(&param->fifo->mutex);
    pthread_cond_broadcast(&param->fifo->cond);
    pthread_mutex_unlock(&param->fifo->mutex);
    pthread_mutex_lock(&param->heap->mutex);
    pthread_cond_broadcast(&param->heap->cond);
    pthread_mutex_unlock(&param->heap->mutex);
}

int    check_burnout(t_param *param, int *finish_count)
{
    int id;
    long long   time_avail;

    id = 0;
    *finish_count = 0;
    while (id != param->number_coder)
    {
        time_avail = get_time() - get_burnout(&param->coder[id]);
        if (get_finished(&param->coder[id]) == 1)
            (*finish_count)++;
        else if (time_avail > param->t_burnout)
        {
            stop_running(param);
            routine_output(param, ACT_BURNOUT, param->coder[id].id);
            return (1);
        }
        id++;
    }
    return (0);
}

void    *burnout(void *arg)
{
    t_param *param;
    int finish_count;

    param = (t_param *)arg;
    while (get_running(param) == 1)
    {
        if (check_burnout(param, &finish_count) == 1)
            return (NULL);
        if (finish_count == param->number_coder)
        {
            stop_running(param);
            routine_output(param, ACT_SUCCESS, 1);
            pthread_mutex_lock(&param->mutex_output);
            pthread_mutex_unlock(&param->mutex_output);
            return (NULL);
        }
        usleep(100);
    }
    return (NULL);
}
