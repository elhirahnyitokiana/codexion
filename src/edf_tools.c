/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf_tools.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: horarivo <horarivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 09:48:46 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 09:49:25 by horarivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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
		if (child_right < heap->size && compare(heap->tab[child_left],
				heap->tab[child_right]))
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
