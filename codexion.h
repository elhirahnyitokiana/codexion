#ifndef CODEXION_H
# define CODEXION_H

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <string.h>

typedef struct  s_fifo
{
    int ids_coder;
    int head;
    int tail;
    int count;
}   t_fifo;

typedef struct  s_dongle
{
    pthread_mutex_t   mutex;
    pthread_cond_t    cond;
    int             is_busy;
    int             available;
    t_fifo          queue;
}   t_dongle;

typedef struct s_param
{
    int     number_coder;
    long    t_burnout;
    long    t_compile;
    long    t_debug;
    long    t_refactor;
    int     n_compilation;
    long    cooldown;
    char    *scheduler;
}   t_param;

t_dongle    g_dongle;
long    start;

int	    ft_isdigit(char *s);
char	*ft_tolower(char *s);
int     ft_atoi(const char *nptr);
int     parse_arg(int argc, char **argv);

#endif