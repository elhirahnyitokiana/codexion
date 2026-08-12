#include "codexion.h"

int main(int argc, char **argv)
{
    parse_arg(argc, argv);
    pthread_t   *threads = malloc(sizeof(pthread_t) * param.number_coder);
    t_dongle dongles = malloc(sizeof(t_dongle) * param.number_coder);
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
    return 0;
}