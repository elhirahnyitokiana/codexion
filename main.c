/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:08 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 09:28:58 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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
	if (alloc_param(param) != 0)
	{
		free_param(param);
		return (1);
	}
	init_mutex(param);
	create_coder(param, param->coder);
	create_thread(param);
	join(param);
	destroy(param);
	free_param(param);
	return (0);
}
