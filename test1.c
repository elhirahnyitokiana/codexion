#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define MAXCODERS 10

typedef struct  s_fifo
{
    int ids_coder[MAXCODERS];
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

t_dongle    g_dongle;
long    start;

void    fifo_init(t_fifo *q)
{
    q->head = 0;
    q->tail = 0;
    q->count = 0;
}

void    fifo_push(t_fifo *q, int id_coder)
{
    q->ids_coder[q->tail] = id_coder;
    q->tail = (q->tail + 1) % MAXCODERS;
    q->count++;
}

int    fifo_check(t_fifo *q)
{
    if(q->count == 0)
        return(-1);
    return (q->ids_coder[q->head]);
}

void fifo_pop(t_fifo *q)
{
    if(q->count > 0)
    {
        q->head = (q->head + 1) % MAXCODERS;
        q->count--;
    }
}

long    get_time()
{
    struct  timeval    tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec*1000 + tv.tv_usec/1000);
}

void    take_dongle(int id_coder)
{
    pthread_mutex_lock(&g_dongle.mutex);
    fifo_push(&g_dongle.queue, id_coder);
    while(g_dongle.is_busy)
        pthread_cond_wait(&g_dongle.cond, &g_dongle.mutex);
    fifo_pop(&g_dongle.queue);
    g_dongle.is_busy = 1;
    printf("[%4ld ms] Coders %d has taken a dongle\n", get_time() - start, id_coder);
    pthread_mutex_unlock(&g_dongle.mutex);
}

void    release_dongle(int id_coder, int cooldown)
{
    pthread_mutex_lock(&g_dongle.mutex);
    g_dongle.available  = get_time() + cooldown;
    g_dongle.is_busy = 0;
    pthread_cond_broadcast(&g_dongle.cond);
    printf("[%4ld ms] Coders %d release a dongle (cooldown: %dms)\n", get_time() - start, id_coder, cooldown);
    pthread_mutex_unlock(&g_dongle.mutex);
}

void*   routine(void *arg)
{
    int id = *(int*)arg;
    take_dongle(id);
    usleep(100000);
    printf("[%4ld ms] Compiling\n", get_time() - start);
    release_dongle(id, 200);
    return NULL;
}


int main(void)
{
    pthread_t   threads[4];
    int id[4];
    start = get_time();
    pthread_mutex_init(&g_dongle.mutex, NULL);
    pthread_cond_init(&g_dongle.cond, NULL);
    g_dongle.is_busy = 0;
    g_dongle.available = 0;
    fifo_init(&g_dongle.queue);
    int i;
    i = 0;
    while(i < 4)
    {
        id[i] = i + 1;
        pthread_create(&threads[i], NULL, routine, &id[i]);
        i++;
    }
    i = 0;
    while(i < 4)
    {
        pthread_join(threads[i], NULL);
        i++;
    }
    pthread_mutex_destroy(&g_dongle.mutex);
    pthread_cond_destroy(&g_dongle.cond);
    return 0;
}

