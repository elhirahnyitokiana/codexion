/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   about_edf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 09:37:17 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 10:07:43 by eralaima         ###   ########.fr       */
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

// static	int	is_priority(t_param *param, t_coder *coder)
// {
// 	int			neighbor_left;
// 	int			neighbor_right;
// 	long long	burnout;

// 	neighbor_left = (coder->id - 2 + param->number_coder) % param->number_coder;
// 	neighbor_right = coder->id % param->number_coder;
// 	burnout = get_burnout(coder);
// 	if (get_burnout(&param->coder[neighbor_left]) < burnout)
// 		return (0);
// 	if (get_burnout(&param->coder[neighbor_right]) < burnout)
// 		return (0);
// 	return (1);
// }

static int	check_heap(t_param *param, t_coder *coder)
{
	t_heap	*heap;
	int	i;
	int	status;

	i = 0;
	status = 1;
	pthread_mutex_lock(&heap->mutex);
	while (i < param->number_coder)
	{
		if (heap->content->coder == coder[i])
		i++;
	if (compare(coder[i], coder[i + 1]) && (take_dongle(coder) != 0))
			status = 0;
		i++;
	}
	pthread_mutex_unlock(&heap->mutex);
	return (status);
}

static void	core_heap(t_param *param, t_coder *coder)
{
	t_heap	*heap;

	heap = param->heap;
	heap_push(heap, coder);
	pthread_cond_broadcast(&heap->cond);
	while (get_running(param) == 1 && (is_priority(param, coder) == 0
			|| take_dongle(coder) != 0))
	{
		pthread_mutex_unlock(&heap->mutex);
		usleep(500);
		pthread_mutex_lock(&heap->mutex);
	}
	heap_pop(heap, coder);
	pthread_cond_broadcast(&heap->cond);
}

int	heap(t_param *param, t_coder *coder, char *act)
{
	pthread_mutex_lock(&param->heap->mutex);
	if (strcmp(act, EDF) == 0)
		core_heap(param, coder);
	pthread_mutex_unlock(&param->heap->mutex);
	return (0);
}
