/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   request.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:21:49 by eralaima          #+#    #+#             */
/*   Updated: 2026/08/27 22:01:55 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void    compiling(t_coder *coder)
{
    set_compilation(coder);
    routine_output(coder->param, ACT_COMPILING, coder->id);
    usleep(coder->param->t_compile*1000);
    coder->is_compiled += 1;
    if (coder->is_compiled >= coder->param->number_coder)
        set_finished(coder);
}

void    debuging(t_coder *coder)
{
    routine_output(coder->param, ACT_DEBUGING, coder->id);
    usleep(coder->param->t_debug*1000); 
}

void    refactoring(t_coder *coder)
{
    routine_output(coder->param, ACT_REFACTORING, coder->id);
    usleep(coder->param->t_refactor*1000);
}