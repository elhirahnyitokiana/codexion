/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: horarivo <horarivo@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:08 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/17 17:02:21 by horarivo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	clean_param(t_param *param)
{
	if (!param)
		return ;
	free(param->fifo);
	free(param->heap);
	free(param->coder);
	free(param->dongle);
	free(param);
}

static int	init_alloc(t_param *param)
{
	param->is_running = 1;
	param->start = get_time();
	param->fifo = ft_calloc(1, sizeof(t_fifo));
	param->heap = ft_calloc(1, sizeof(t_heap));
	param->coder = ft_calloc(param->number_coder, sizeof(t_coder));
	param->dongle = ft_calloc(param->number_coder, sizeof(t_dongle));
	if (!param->fifo || !param->heap || !param->coder || !param->dongle)
		return (1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_param	*param;

	param = ft_calloc(1, sizeof(t_param));
	if (!param)
		return (1);
	if (parse_arg(param, argc, argv) == 0)
	{
		free(param);
		return (1);
	}
	if (init_alloc(param) != 0)
	{
		clean_param(param);
		return (1);
	}
	init_mutex(param);
	create_coder(param, param->coder);
	create_thread(param);
	join(param);
	destroy(param);
	clean_param(param);
	return (0);
}
