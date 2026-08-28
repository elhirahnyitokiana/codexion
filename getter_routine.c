/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getter_routine.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:16 by eralaima          #+#    #+#             */
/*   Updated: 2026/08/27 19:12:25 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int get_running(t_param *param)
{
    int status;

    status = 0;
    pthread_mutex_lock(&param->mutex_is_running);
    status = param->is_running;
    pthread_mutex_unlock(&param->mutex_is_running);
    return (status);
}

int get_finished(t_coder *coder)
{
    int status;

    status = 0;
    pthread_mutex_lock(&coder->mutex_is_finished);
    status = coder->is_finished;
    pthread_mutex_unlock(&coder->mutex_is_finished);
    return (status);
}

int get_deadline(t_coder *coder)
{
    int status;

    status = 0;
    pthread_mutex_lock(&coder->mutex_deadline);
    status = coder->deadline;
    pthread_mutex_unlock(&coder->mutex_deadline);
    return (status);
}
