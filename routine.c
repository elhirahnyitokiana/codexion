/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:12 by eralaima          #+#    #+#             */
/*   Updated: 2026/08/28 07:46:58 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*routine(void *arg)
{
    t_coder *coder;
    
    coder = (t_coder *)arg;
    while(get_running(coder->param) != 0 && get_finished(coder) == 0)
    {
        if (take_dongle(coder) == 0)
        {
            compiling(coder);
            release_dongle(coder, coder->param);
            debuging(coder);
            refactoring(coder);
            usleep(coder->param->cooldown*1000);  
        }
        else
            usleep(1000);
    }
	return (NULL);
}