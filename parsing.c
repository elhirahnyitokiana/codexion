/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:21 by eralaima          #+#    #+#             */
/*   Updated: 2026/08/27 12:17:22 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int parse_arg(t_param *param, int argc, char **argv)
{
    if(argc == 9)
    {
        if(ft_isdigit(argv[1]))
        {
            param->number_coder = ft_atoi(argv[1]);
            if (param->number_coder <= 0)
            {
                printf("Please, enter valid number for coders\n");
                return 0;
            }
        }
        else
        {
            printf("Number for coders should be digit");
            return 0;
        }
        if(ft_isdigit(argv[2]))
        {
            param->t_burnout = ft_atoi(argv[2]);
            if (param->t_burnout <= 0)
            {
                printf("Please, enter valid time to burnout\n");
                return 0;
            }
        }
        else
        {
            printf("Time to burnout should be digit");
            return 0;
        }
        if(ft_isdigit(argv[3])){
            param->t_compile = ft_atoi(argv[3]);
            if (param->t_compile <= 0)
                {
                    printf("Please, enter valid time to compile");
                    return 0;
                }
        }
        else
        {
            printf("Time to compile should be digit");
            return 0;
        }
        if(ft_isdigit(argv[4]))
        {
            param->t_debug = ft_atoi(argv[4]);
            if (param->t_debug <= 0)
                    {
                        printf("Please, enter valid time to debug");
                        return 0;
                    }
        }
        else
        {
            printf("Time to debug should be digit");
            return 0;
        }
        if(ft_isdigit(argv[5]))
        {        
            param->t_refactor = ft_atoi(argv[5]);
            if (param->t_refactor <= 0)
                {
                    printf("Please, enter valid time to refactor");
                    return 0;
                }
        }
        else
        {
            printf("Time to refactor should be digit");
            return 0;
        }
        if(ft_isdigit(argv[6]))
        {
            param->n_compilation = ft_atoi(argv[6]);
            if (param->n_compilation <= 0)
                {
                    printf("Please, enter valid number of compiles required");
                    return 0;
                }
        }
        else
        {
            printf("Number of compiles required should be digit");
            return 0;
        }
        if(ft_isdigit(argv[7]))
        {
            param->cooldown = ft_atoi(argv[7]);
            if (param->cooldown <= 0)
                {
                    printf("Please, enter valid cooldown");
                    return 0;
                }
        }
        else
        {
            printf("Cooldown should be digit");
            return 0;
        }       
        ft_tolower(argv[8]);
        if(
            argv[8] && (strcmp(argv[8], "fifo") == 0 || strcmp(argv[8], "edf") == 0)
        )
        {
            param->scheduler = argv[8];
            printf("ok 8\n");
        }
        else
            printf("Please, enter valid scheduler: FIFO or EDF");
    }
    else
        printf("Error of arguments");
    return 0;
}