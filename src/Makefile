# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/08/27 12:17:49 by eralaima          #+#    #+#              #
#    Updated: 2026/09/10 09:34:20 by eralaima         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = codexion
SRCS = main.c \
	   tools.c \
	   parsing.c \
	   about_coder.c \
	   about_thread.c \
	   about_dongle.c \
	   about_fifo.c \
	   about_edf.c \
	   about_burnout.c \
	   edf_tools.c \
	   time_output.c \
	   routine.c \
	   getter_routine.c \
	   setter_routine.c \
	   request.c
OBJS = $(SRCS:.c=.o)
CC = cc
CFLAGS = -Wall -Werror -Wextra -pthread -g

all : $(NAME)

$(NAME) : $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o:%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean : clean
	rm -f $(NAME)

re : fclean all

.PHONY : all clean fclean re