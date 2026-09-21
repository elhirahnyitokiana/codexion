/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:21 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 09:29:09 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	free_param(t_param *param)
{
	if (!param)
		return ;
	free(param->fifo);
	free(param->heap);
	free(param->coder);
	free(param->dongle);
	free(param);
}

int	alloc_param(t_param *param)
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

static int	check_param(t_param *param, char **argv)
{
	param->number_coder = ft_atoi(argv[1]);
	param->t_burnout = ft_atoi(argv[2]);
	param->t_compile = ft_atoi(argv[3]);
	param->t_debug = ft_atoi(argv[4]);
	param->t_refactor = ft_atoi(argv[5]);
	param->n_compilation = ft_atoi(argv[6]);
	param->cooldown = ft_atoi(argv[7]);
	if (param->number_coder <= 0 || param->t_burnout <= 0
		|| param->t_compile <= 0 || param->t_debug <= 0
		|| param->t_refactor <= 0 || param->n_compilation <= 0
		|| param->cooldown < 0)
		return (0);
	return (1);
}

int	parse_arg(t_param *param, int argc, char **argv)
{
	int	i;

	ft_tolower(argv[8]);
	if (argc != 9 || check_param(param, argv) == 0 || (
			strcmp(argv[8], "fifo") != 0 && strcmp(
				argv[8], "edf") != 0))
	{
		printf("Error of arguments\n");
		return (0);
	}
	i = 1;
	while (i <= 7)
	{
		if (!ft_isdigit(argv[i]))
		{
			printf("Error of arguments\n");
			return (0);
		}
		i++;
	}
	param->scheduler = argv[8];
	return (1);
}
