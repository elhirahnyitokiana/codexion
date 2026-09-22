/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:12 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 11:03:06 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	compiling(t_coder *coder)
{
	set_burnout(coder);
	set_compilation(coder);
	routine_output(coder->param, ACT_COMPILING, coder->id);
	usleep(coder->param->t_compile * 1000);
	coder->is_compiled += 1;
}

static void	debuging(t_coder *coder)
{
	routine_output(coder->param, ACT_DEBUGING, coder->id);
	usleep(coder->param->t_debug * 1000);
}

static void	refactoring(t_coder *coder)
{
	routine_output(coder->param, ACT_REFACTORING, coder->id);
	usleep(coder->param->t_refactor * 1000);
}

void	routine_output(t_param *param, char *act, int i)
{
	long long	now;

	now = diff_time(param);
	pthread_mutex_lock(&param->mutex_output);
	if (strcmp(act, ACT_COMPILING) == 0)
		printf(OUTPUT_COMPILING, now, i);
	else if (strcmp(act, ACT_FAILED) == 0)
		printf(OUTPUT_FAILED, now, i);
	else if (strcmp(act, ACT_DEBUGING) == 0)
		printf(OUTPUT_DEBUGING, now, i);
	else if (strcmp(act, ACT_REFACTORING) == 0)
		printf(OUTPUT_REFACTORING, now, i);
	else if (strcmp(act, ACT_DONGLE) == 0)
		printf(OUTPUT_DONGLE, now, i);
	else if (strcmp(act, ACT_SUCCESS) == 0)
		printf(OUTPUT_SUCCESS);
	else if (strcmp(act, ACT_BURNOUT) == 0)
		printf(OUTPUT_BURNOUT, now, i);
	pthread_mutex_unlock(&param->mutex_output);
}

void	*routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *) arg;
	if (coder->param->n_compilation == 0)
		set_finished(coder);
	while (get_running(
			coder->param) != 0 && get_finished(
			coder) == 0 && coder->is_compiled < coder->param->n_compilation)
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
