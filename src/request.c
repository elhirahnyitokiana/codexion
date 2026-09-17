/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   request.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:21:49 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/16 08:43:21 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	compiling(t_coder *coder)
{
	set_burnout(coder);
	set_compilation(coder);
	routine_output(coder->param, ACT_COMPILING, coder->id);
	usleep(coder->param->t_compile * 1000);
	coder->is_compiled += 1;
	if (coder->is_compiled >= coder->param->n_compilation)
		set_finished(coder);
}

void	debuging(t_coder *coder)
{
	routine_output(coder->param, ACT_DEBUGING, coder->id);
	usleep(coder->param->t_debug * 1000);
}

void	refactoring(t_coder *coder)
{
	routine_output(coder->param, ACT_REFACTORING, coder->id);
	usleep(coder->param->t_refactor * 1000);
}
