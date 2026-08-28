# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: eralaima <eralaima@student.42antananari    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/08/27 12:17:49 by eralaima          #+#    #+#              #
#    Updated: 2026/08/28 07:49:07 by eralaima         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = codexion
SRCS = main.c \
	   tools.c \
	   parsing.c \
	   about_coder.c \
	   about_thread.c \
	   about_dongle.c \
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