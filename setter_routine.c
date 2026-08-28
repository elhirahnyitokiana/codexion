/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setter_routine.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 18:46:43 by eralaima          #+#    #+#             */
/*   Updated: 2026/08/27 19:12:36 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void    set_deadline(t_coder *coder)
{
    pthread_mutex_lock(&coder->mutex_deadline);
    coder->deadline = get_time();
    pthread_mutex_unlock(&coder->mutex_deadline);
}

void    set_finished(t_coder *coder)
{
    pthread_mutex_lock(&coder->mutex_is_finished);
    coder->is_finished = 1;
    pthread_mutex_unlock(&coder->mutex_is_finished);
}

void    set_compilation(t_coder *coder)
{
    pthread_mutex_lock(&coder->mutex_last_compile);
    coder->last_compile = get_time();
    pthread_mutex_unlock(&coder->mutex_last_compile);
}