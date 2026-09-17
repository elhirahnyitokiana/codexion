/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:08 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/14 10:42:07 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_param	*param;
	t_coder	*coder;

	param = ft_calloc(1, sizeof(t_param));
	if (!param)
		return (1);
	if (parse_arg(param, argc, argv) == 0)
		return (1);
	param->is_running = 1;
	param->start = get_time();
	param->fifo = ft_calloc(1, sizeof(t_fifo));
	param->heap = ft_calloc(1, sizeof(t_heap));
	param->coder = ft_calloc(param->number_coder, sizeof(t_coder));
	param->dongle = ft_calloc(param->number_coder, sizeof(t_dongle));
	coder = param->coder;
	if (!param->fifo || !param->heap ||
			!param->coder || !param->dongle)
	{
		free(param->fifo);
		free(param->heap);
		free(param->coder);
		free(param->dongle);
		return (1);
	}
	init_mutex(param);
	create_coder(param, coder);
	create_thread(param);
	join(param);
	destroy(param);
	free(param->fifo);
	free(param->heap);
	free(param->coder);
	free(param->dongle);
	free(param);
	return (0);
}
