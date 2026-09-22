/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   about_thread.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:30 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/18 11:10:15 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	init_mutex(t_param *param)
{
	int	i;

	i = 0;
	while (i < param->number_coder)
	{
		pthread_mutex_init(&param->dongle[i].mutex, NULL);
		pthread_mutex_init(&param->coder[i].mutex_deadline, NULL);
		pthread_mutex_init(&param->coder[i].mutex_last_compile, NULL);
		pthread_mutex_init(&param->coder[i].mutex_is_finished, NULL);
		i++;
	}
	pthread_mutex_init(&param->fifo->mutex, NULL);
	pthread_mutex_init(&param->heap->mutex, NULL);
	pthread_mutex_init(&param->mutex_output, NULL);
	pthread_mutex_init(&param->mutex_is_running, NULL);
	pthread_cond_init(&param->fifo->cond, NULL);
	pthread_cond_init(&param->heap->cond, NULL);
}

void	destroy(t_param *param)
{
	int	i;

	i = 0;
	while (i < param->number_coder)
	{
		pthread_mutex_destroy(&param->dongle[i].mutex);
		pthread_mutex_destroy(&param->coder[i].mutex_deadline);
		pthread_mutex_destroy(&param->coder[i].mutex_last_compile);
		pthread_mutex_destroy(&param->coder[i].mutex_is_finished);
		i++;
	}
	pthread_mutex_destroy(&param->fifo->mutex);
	pthread_mutex_destroy(&param->heap->mutex);
	pthread_mutex_destroy(&param->mutex_output);
	pthread_mutex_destroy(&param->mutex_is_running);
	pthread_cond_destroy(&param->fifo->cond);
	pthread_cond_destroy(&param->heap->cond);
}

void	create_thread(t_param *param)
{
	int	i;

	i = 0;
	pthread_create(&param->monitoring_burnout, NULL, burnout, param);
	while (i < param->number_coder)
	{
		pthread_create(&param->coder[i].thread_id, NULL, routine,
			&param->coder[i]);
		i++;
	}
}

void	join(t_param *param)
{
	int	i;

	i = 0;
	while (i < param->number_coder)
	{
		pthread_join(param->coder[i].thread_id, NULL);
		i++;
	}
	pthread_join(param->monitoring_burnout, NULL);
}
