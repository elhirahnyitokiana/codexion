/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_output.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:18:00 by eralaima          #+#    #+#             */
/*   Updated: 2026/08/27 12:18:01 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long    get_time(void)
{
    struct  timeval    tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec*1000 + tv.tv_usec/1000);
}

long long   diff_time(t_param *param)
{
    return (get_time() - param->start);
}

void    routine_output(t_param *param, char *act, int i)
{
    long long   now;

    now = diff_time(param);
    pthread_mutex_lock(&param->mutex_output);
    if (strcmp(act, ACT_COMPILING) == 0)
        printf(OUTPUT_COMPILING, now, i);
    else if(strcmp(act, ACT_FAILED) == 0)
        printf(OUTPUT_FAILED, now, i);
    else if(strcmp(act, ACT_DEBUGING) == 0)
        printf(OUTPUT_DEBUGING, now, i);
    else if(strcmp(act, ACT_REFACTORING) == 0)
        printf(OUTPUT_REFACTORING, now, i);
    else if(strcmp(act, ACT_DONGLE) == 0)
        printf(OUTPUT_DONGLE, now, i);
    else if(strcmp(act, ACT_SUCCESS) == 0)
        printf(OUTPUT_SUCCESS, now);
    else if(strcmp(act, ACT_BURNOUT) == 0)
        printf(OUTPUT_BURNOUT, now, i);
    pthread_mutex_unlock(&param->mutex_output);
}