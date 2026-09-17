/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:12 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/16 11:14:13 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *) arg;
	while (get_running(coder->param) != 0
			&& get_finished(coder) == 0
	&& coder->is_compiled <= coder->param->n_compilation)
	{
		if (is_fifo(coder->param))
			fifo(coder->param, coder, FIFO);
		else
			heap(coder->param, coder, EDF);
		if (get_running(coder->param) == 0)
			break ;
		compiling(coder);
			release_dongle(coder, coder->param);
		if (get_running(coder->param) != 0)
			debuging(coder);
		if (get_running(coder->param) != 0)
			refactoring(coder);
		if (coder->is_compiled >= coder->param->n_compilation)
        	set_finished(coder);
	}
	return (NULL);
}
