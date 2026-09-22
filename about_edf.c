/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   about_edf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 09:37:17 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 11:00:50 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	heap_push(t_heap *heap, t_coder *coder)
{
	int	i;

	i = heap->size;
	heap->tab[i] = coder;
	heap->size++;
	while (i > 0)
	{
		if (compare(heap->tab[i], heap->tab[(i - 1) / 2]))
		{
			swap(heap->tab, i, (i - 1) / 2);
			i = (i - 1) / 2;
		}
		else
			break ;
	}
}

void	heap_pop(t_heap *heap, t_coder *coder)
{
	int	i;

	i = 0;
	while (i < heap->size)
	{
		if (heap->tab[i] == coder)
			break ;
		i++;
	}
	if (i == heap->size)
		return ;
	heap->size--;
	heap->tab[i] = heap->tab[heap->size];
	while (i > 0 && compare(heap->tab[i], heap->tab[(i - 1) / 2]))
	{
		swap(heap->tab, i, (i - 1) / 2);
		i = (i - 1) / 2;
	}
	check_deadline(heap, i);
}

static	int	is_priority(t_param *param, t_coder *coder)
{
	return (param->heap->size > 0 && param->heap->tab[0] == coder);
}

static void	moteur_heap(t_param *param, t_coder *coder)
{
	t_heap	*heap;
	int		taken;

	heap = param->heap;
	heap_push(heap, coder);
	pthread_cond_broadcast(&heap->cond);
	while (get_running(param) == 1 && is_priority(param, coder) == 0)
	{
		pthread_mutex_unlock(&heap->mutex);
		usleep(500);
		pthread_mutex_lock(&heap->mutex);
	}
	taken = 1;
	while (get_running(param) == 1 && taken != 0)
	{
		pthread_mutex_unlock(&heap->mutex);
		taken = take_dongle(coder);
		pthread_mutex_lock(&heap->mutex);
		if (taken != 0)
			usleep(500);
	}
	heap_pop(heap, coder);
	pthread_cond_broadcast(&heap->cond);
}

int	heap(t_param *param, t_coder *coder, char *act)
{
	pthread_mutex_lock(&param->heap->mutex);
	if (strcmp(act, EDF) == 0)
		moteur_heap(param, coder);
	pthread_mutex_unlock(&param->heap->mutex);
	return (0);
}
