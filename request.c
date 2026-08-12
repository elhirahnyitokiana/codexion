#include "codexion.h"

void    request_dongle(int id_coder)
{
    pthread_mutex_lock(&g_dongle.mutex);
    fifo_push(id_coder);
    g_dongle.timestamp = get_time();
    fifo_push_time(g_dongle.timestamp);
    while(g_dongle.is_busy)
        pthread_cond_wait(&g_dongle.cond, &g_dongle.mutex);
    fifo_check(&g_dongle.queue);
    fifo_pop(&g_dongle.queue);
    g_dongle.is_busy = 1;
    printf("[%4ld ms] Coders %d has taken a dongle\n", get_time() - start, id_coder);
    pthread_mutex_unlock(&g_dongle.mutex);
}

void    compiling(int id_coder)
{
    while(get_time() < param.t_compile)
    {
        usleep(param.t_compile);
    }
    printf("[%4ld ms] Coders %d has compiling\n", get_time() - start, id_coder);

}