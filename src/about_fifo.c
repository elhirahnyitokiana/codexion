/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   about_fifo.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: horarivo <horarivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 11:39:15 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/17 16:23:42 by horarivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	fifo_push(t_fifo *fifo, t_coder *coder)
{
	t_queue	*queue;

	queue = malloc(sizeof(t_queue));
	if (queue == NULL)
		return (1);
	queue->content = coder;
	queue->next = NULL;
	if (fifo->head == NULL)
	{
		fifo->head = queue;
		fifo->tail = queue;
	}
	else
	{
		fifo->tail->next = queue;
		fifo->tail = queue;
	}
	return (0);
}

static int	fifo_pop(t_fifo *fifo)
{
	t_queue	*tmp;

	tmp = fifo->head;
	if (fifo->head == NULL)
		return (1);
	fifo->head = tmp->next;
	if (fifo->head == NULL)
		fifo->tail = NULL;
	free(tmp);
	return (0);
}

static void	fifo_and_queue(t_param *param, t_coder *coder)
{
	int	taken;

	fifo_push(param->fifo, coder);
	while (get_running(param) == 1
		&& param->fifo->head->content != coder)
		pthread_cond_wait(&param->fifo->cond, &param->fifo->mutex);
	taken = 1;
	while (get_running(param) == 1 && taken != 0)
	{
		pthread_mutex_unlock(&param->fifo->mutex);
		taken = take_dongle(coder);
		pthread_mutex_lock(&param->fifo->mutex);
		if (taken != 0)
			usleep(1000);
	}
	fifo_pop(param->fifo);
}

int	fifo(t_param *param, t_coder *coder, char *act)
{
	pthread_mutex_lock(&param->fifo->mutex);
	if (strcmp(act, FIFO) == 0)
		fifo_and_queue(param, coder);
	pthread_mutex_unlock(&param->fifo->mutex);
	return (0);
}
