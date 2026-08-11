#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tools.c"

int main(int argc, char **argv)
{
    int     n;
    long    t_burnout;
    long    t_compile;
    long    t_debug;
    long    t_refactor;
    int     n_compilation;
    long    cooldown;
    char    *scheduler;

    if(argc == 9)
    {
        if(ft_isdigit(argv[1])){
            n = atoi(argv[1]);
            printf("ok 1\n");}
        else
            printf("Please, enter valid number for coders");
        if(ft_isdigit(argv[2])){
            t_burnout = atoi(argv[2]);
            printf("ok 2\n");}
        if(ft_isdigit(argv[3])){
            t_compile = atoi(argv[3]);
            printf("ok 3\n");}
        if(ft_isdigit(argv[4])){
            t_debug = atoi(argv[4]);
            printf("ok 4\n");}
        if(ft_isdigit(argv[5])){        
            t_refactor = atoi(argv[5]);
            printf("ok 5\n");}
        if(ft_isdigit(argv[6])){
            n_compilation = atoi(argv[6]);
            printf("ok 6\n");}
        if(ft_isdigit(argv[7])){
            cooldown = atoi(argv[7]);
            printf("ok 7\n");}
        ft_tolower(argv[8]);
        if(
            argv[8] && (strcmp(argv[8], "fifo") == 0 || strcmp(argv[8], "edf") == 0)
        ){
            scheduler = argv[8];
            printf("ok 8\n");}
        else
            printf("Please, enter valid scheduler: FIFO or EDF");
    }
    else
        printf("Error of arguments");
    return 0;
}