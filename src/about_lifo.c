/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   about_lifo.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 11:39:15 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 13:02:35 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	lifo_push(t_fifo *fifo, t_coder *coder)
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
		queue->next = fifo->head;
		fifo->head = queue;
	}
	return (0);
}

static int	lifo_pop(t_fifo *fifo, t_coder *coder)
{
	t_queue	*tmp;

	tmp = fifo->head;
	if (fifo->head == NULL)
		return (1);
	while (tmp->content != coder && tmp != NULL)
	{
		tmp->previous = tmp;
		tmp->next = tmp;
		tmp = tmp->next;
	}
	if (fifo->tail->content = coder)
		fifo->tail = NULL;
	free(tmp);
	return (0);
}

static void	lifo_and_queue(t_param *param, t_coder *coder)
{
	lifo_push(param->fifo, coder);
	while (get_running(param) == 1 && (
			param->fifo->head->content != coder || take_dongle(coder) != 0))
	{
		if (param->fifo->head->content == coder)
		{
			pthread_mutex_unlock(&param->fifo->mutex);
			usleep(1000);
			pthread_mutex_lock(&param->fifo->mutex);
		}
		else
			pthread_cond_wait(&param->fifo->cond, &param->fifo->mutex);
	}
	lifo_pop(param->fifo);
}

int	fifo(t_param *param, t_coder *coder, char *act)
{
	pthread_mutex_lock(&param->fifo->mutex);
	if (strcmp(act, FIFO) == 0)
		lifo_and_queue(param, coder);
	pthread_mutex_unlock(&param->fifo->mutex);
	return (0);
}
