#include "codexion.h"

void    fifo_init(t_fifo *q)
{
    q->head = 0;
    q->tail = 0;
    q->count = 0;
}

void    fifo_push(t_fifo *q, int id_coder)
{
    q->ids_coder[q->tail] = id_coder;
    q->tail = (q->tail + 1) % param.number_coder;
    q->count++;
}

void    fifo_push_time(t_fifo *q, long coder_time)
{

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
        q->head = (q->head + 1) % param.number_coder;
        q->count--;
    }
}

long    get_time()
{
    struct  timeval    tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec*1000 + tv.tv_usec/1000);
}