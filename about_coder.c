/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_coder.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:43 by eralaima          #+#    #+#             */
/*   Updated: 2026/08/27 22:27:53 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static  void init_coder(t_param *param, t_coder *coder, int i)
{
    param->coder[i].id = i + 1;
    param->coder[i].left_dongle = NULL;
    param->coder[i].right_dongle = NULL;
    param->coder[i].last_compile = 0;
    param->coder[i].deadline = get_time();
    param->coder[i].deadline = coder->deadline - coder->last_compile;
    param->coder[i].is_finished = 0;
}

static  void dongle_per_coder(t_param *param, t_coder *coder, int i)
{
    int next_id;

    init_coder(param, coder, i);
    if (param->number_coder > 1)
    {
        next_id = (i + 1) % param->number_coder;
        if (i < next_id)
        {
            coder[i].left_dongle = &param->dongle[i];
            coder[i].right_dongle = &param->dongle[next_id];
        }
        else
        {
            coder[i].left_dongle = &param->dongle[next_id];
            coder[i].right_dongle = &param->dongle[i];
        }
    }
    else
    {
        coder[i].left_dongle = &param->dongle[i];
        coder[i].right_dongle = NULL;
    }
}

static void    index_dongle(char *tab_id, int i)
{
    int len;
    int tmp;
    len = 0;
    tmp = i;
    while (tmp >= 0)
    {
        tmp = (tmp / 26) - 1;
        len++;
    }
    tab_id[len] = '\0';
    tmp = i;
    while (i >= 0)
    {
        tab_id[--len] = (i % 26) + 'A';
        i = (i / 26) - 1;
    }
}

void    *create_coder(t_param *param, t_coder *coder)
{
    int i;
    i = 0;
    while (i < param->number_coder)
    {
        dongle_per_coder(param, coder, i);
        index_dongle(param->dongle[i].id, i);
        param->dongle[i].available = 0;
        param->dongle[i].param = param;
        param->coder[i].param = param;
        i++;
    }
    return (NULL);
}