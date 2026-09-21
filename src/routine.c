/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: horarivo <horarivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:12 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 10:48:48 by horarivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	routine_cycle(t_coder *coder)
{
	if (is_fifo(coder->param))
		fifo(coder->param, coder, FIFO);
	else
		heap(coder->param, coder, EDF);
	if (get_running(coder->param) == 0)
		return ;
	compiling(coder);
	release_dongle(coder, coder->param);
	if (get_running(coder->param) != 0)
		debuging(coder);
	if (get_running(coder->param) != 0)
		refactoring(coder);
	if (coder->is_compiled >= coder->param->n_compilation)
		set_finished(coder);
}

void	*routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->param->n_compilation == 0)
	{
		set_finished(coder);
		return (NULL);
	}
	while (get_running(coder->param) != 0 && get_finished(coder) == 0
		&& coder->is_compiled < coder->param->n_compilation)
		routine_cycle(coder);
	return (NULL);
}
