# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: llarrive <llarrive@student.42vienna.c      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/28 14:32:49 by llarrive          #+#    #+#              #
#    Updated: 2025/10/28 14:32:54 by llarrive         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


########## ARGUMENTS ##########

CC = cc

CFLAGS = -Wall -Wextra -Werror

NAME = libftprintf.a

########## VARIABLES ##########

SRCS = ft_printf.c ft_print_str.c ft_print_base.c ft_print_ptr.c

OBJS = $(SRCS:.c=.o)

########## RULES ##########

all: $(NAME)

$(NAME) : $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -I. -c $< -o $@

clean :
	rm -rf $(OBJS)

fclean :
	rm -rf $(OBJS) $(NAME)

re : fclean all

.PHONY: clean fclean re all
