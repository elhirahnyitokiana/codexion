/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/27 12:17:37 by eralaima          #+#    #+#             */
/*   Updated: 2026/09/22 14:27:23 by eralaima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>

# define MAXCODERS 300

# define OUTPUT_COMPILING "[%lldms] %d is compiling\n"
# define OUTPUT_DEBUGING "[%lldms] %d is debugging\n"
# define OUTPUT_REFACTORING "[%lldms] %d is refactoring\n"
# define OUTPUT_BURNOUT "[%lldms] %d has burned out\n"
# define OUTPUT_DONGLE "[%lldms] %d has taken a dongle\n"
# define OUTPUT_SUCCESS "All coders have compiled successfully.\n"
# define OUTPUT_FAILED "[%lldms] %d failed to take dongle\n"

# define ACT_COMPILING "compile"
# define ACT_DEBUGING "debug"
# define ACT_REFACTORING "refact"
# define ACT_BURNOUT "burnout"
# define ACT_DONGLE "dongle"
# define ACT_FAILED "fail"
# define ACT_SUCCESS "success"
# define FIFO "fifo"
# define EDF "edf"

typedef struct s_param	t_param;
typedef struct s_coder	t_coder;
typedef struct s_dongle	t_dongle;
typedef struct s_queue	t_queue;

typedef struct s_queue
{
	t_coder			*content;
	struct s_queue	*next;
}	t_queue;

typedef struct s_fifo
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_queue			*head;
	t_queue			*tail;
}	t_fifo;

typedef struct s_heap
{
	t_coder			*coder;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				size;
	t_coder			*tab[MAXCODERS];
}	t_heap;

typedef struct s_param
{
	t_dongle		*dongle;
	t_coder			*coder;
	t_fifo			*fifo;
	t_heap			*heap;
	pthread_t		thread;
	pthread_t		monitoring_burnout;
	pthread_mutex_t	mutex_output;
	pthread_mutex_t	mutex_is_running;
	long long		start;
	int				is_running;
	int				number_coder;
	int				t_burnout;
	int				t_compile;
	int				t_debug;
	int				t_refactor;
	int				n_compilation;
	int				cooldown;
	char			*scheduler;
}	t_param;

typedef struct s_dongle
{
	t_param			*param;
	pthread_mutex_t	mutex;
	char			id[10];
	int				available;
	int				timestamp;
}	t_dongle;

typedef struct s_coder
{
	t_param			*param;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	pthread_mutex_t	mutex_last_compile;
	pthread_mutex_t	mutex_deadline;
	pthread_mutex_t	mutex_is_finished;
	pthread_t		thread_id;
	int				id;
	int				is_compiled;
	long long		last_compile;
	long long		burnout;
	int				is_finished;
}	t_coder;

int			ft_isdigit(char *s);
char		*ft_tolower(char *s);
int			ft_atoi(const char *nptr);
void		*ft_calloc(size_t nmemb, size_t size);
int			parse_arg(t_param *param, int argc, char **argv);
void		free_param(t_param *param);
int			alloc_param(t_param *param);
long long	get_time(void);
long long	diff_time(t_param *param);
void		*create_coder(t_param *param, t_coder *coder);
void		init_mutex(t_param *param);
void		destroy(t_param *param);
void		create_thread(t_param *param);
void		join(t_param *param);
void		*routine(void *arg);
void		*burnout(void *arg);
void		routine_output(t_param *param, char *act, int i);
int			is_fifo(t_param *param);
int			take_dongle(t_coder *coder);
void		release_dongle(t_coder *coder, t_param *param);
int			is_dongle_sleep(t_dongle *dongle, t_param *param);
long long	get_running(t_param *param);
long long	get_finished(t_coder *coder);
long long	get_burnout(t_coder *coder);
void		set_burnout(t_coder *coder);
void		set_finished(t_coder *coder);
void		set_compilation(t_coder *coder);
int			fifo(t_param *param, t_coder *coder, char *act);
int			lifo(t_param *param, t_coder *coder, char *act);
int			compare(t_coder *coder_a, t_coder *coder_b);
void		swap(t_coder **tab, int i, int j);
void		check_deadline(t_heap *heap, int i);
int			heap(t_param *param, t_coder *coder, char *act);
int			check_burnout(t_param *param, int *finish_count);

#endif
