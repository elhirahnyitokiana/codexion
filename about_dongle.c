/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   about_dongle.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:16:58 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/21 09:42:19 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	take_left_dongle(t_coder *coder)
{
	if (!coder || !coder->left_dongle)
		return (1);
	pthread_mutex_lock(&coder->left_dongle->mutex);
	if (is_dongle_sleep(coder->left_dongle, coder->param))
	{
		pthread_mutex_unlock(&coder->left_dongle->mutex);
		return (1);
	}
	routine_output(coder->param, ACT_DONGLE, coder->id);
	return (0);
}

static int	take_right_dongle(t_coder *coder)
{
	while (get_running(coder->param) == 1)
	{
		pthread_mutex_lock(&coder->right_dongle->mutex);
		if (!is_dongle_sleep(coder->right_dongle, coder->param))
		{
			routine_output(coder->param, ACT_DONGLE, coder->id);
			return (0);
		}
		pthread_mutex_unlock(&coder->right_dongle->mutex);
		usleep(500);
	}
	return (1);
}

int	take_dongle(t_coder *coder)
{
	if (take_left_dongle(coder) != 0)
		return (1);
	if (!coder->right_dongle)
	{
		while (get_running(coder->param) == 1)
			usleep(500);
		pthread_mutex_unlock(&coder->left_dongle->mutex);
		return (1);
	}
	if (take_right_dongle(coder) == 0)
		return (0);
	pthread_mutex_unlock(&coder->left_dongle->mutex);
	return (1);
}

void	release_dongle(t_coder *coder, t_param *param)
{
	long long	now;

	(void) param;
	now = diff_time(param);
	if (!coder)
		return ;
	coder->left_dongle->available = now + param->cooldown;
	if (coder->right_dongle != NULL)
		coder->right_dongle->available = now + param->cooldown;
	pthread_mutex_unlock(&coder->left_dongle->mutex);
	if (coder->right_dongle != NULL)
		pthread_mutex_unlock(&coder->right_dongle->mutex);
	if (is_fifo(param))
	{
		pthread_mutex_lock(&param->fifo->mutex);
		pthread_cond_broadcast(&param->fifo->cond);
		pthread_mutex_unlock(&param->fifo->mutex);
	}
	else
	{
		pthread_mutex_lock(&param->heap->mutex);
		pthread_cond_broadcast(&param->heap->cond);
		pthread_mutex_unlock(&param->heap->mutex);
	}
}

int	is_dongle_sleep(t_dongle *dongle, t_param *param)
{
	if (diff_time(param) < dongle->available)
		return (1);
	return (0);
}
