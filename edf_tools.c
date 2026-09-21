/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf_tools.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 09:48:46 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 09:32:21 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

long long	diff_time(t_param *param)
{
	return (get_time() - param->start);
}

int	compare(t_coder *coder_a, t_coder *coder_b)
{
	return (get_burnout(coder_a) < get_burnout(coder_b));
}

void	swap(t_coder **tab, int i, int j)
{
	t_coder	*tmp;

	tmp = tab[i];
	tab[i] = tab[j];
	tab[j] = tmp;
}

void	check_deadline(t_heap *heap, int i)
{
	int	child_left;
	int	child_right;
	int	min;
	int	j;

	j = (i * 2) + 1;
	while (j < heap->size)
	{
		child_left = j;
		child_right = j + 1;
		min = child_left;
		if (child_right < heap->size && compare(
				heap->tab[child_left], heap->tab[child_right]))
			min = child_right;
		if (compare(heap->tab[min], heap->tab[i]))
		{
			swap(heap->tab, min, i);
			i = min;
		}
		else
			break ;
	}
}
