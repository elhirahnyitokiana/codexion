/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:08 by eralaima          #+#    #+#             */
/*   Updated: 2026/08/27 21:56:28 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int main(int argc, char **argv)
{
    t_param     *param;
    t_coder     *coder;

    param = malloc(sizeof(t_param));
    if (!param)
    return (1);
    parse_arg(param, argc, argv);
    param->is_running = 1;
    param->start = get_time();
    param->queue = malloc(sizeof(t_queue));
    param->heap = malloc(sizeof(t_heap));
    param->coder = malloc(sizeof(t_coder) * param->number_coder);
    param->dongle = malloc(sizeof(t_dongle) * param->number_coder);
    coder = param->coder;
    if (!param->queue || !param->heap ||
        !param->coder || !param->dongle)
    {
        free(param->queue);
        free(param->heap);
        free(param->coder);
        free(param->dongle);
        return (1);
    }
    init_mutex(param);
    create_coder(param, coder);
    create_thread(param);
    join(param);
    destroy(param);
    free(param->queue);
    free(param->heap);
    free(param->coder);
    free(param->dongle);
    free(param);
    return 0;
}