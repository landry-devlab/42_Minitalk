# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: llarrive <llarrive@student.42vienna.c      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/28 07:15:22 by llarrive          #+#    #+#              #
#    Updated: 2026/04/03 09:12:07 by llarrive         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

########## ARGUMENTS ##########

CC = cc

CFLAGS = -Wall -Wextra -Werror

CLIENT = client
SERVER = server

CLIENT_BONUS = client_bonus
SERVER_BONUS = server_bonus


FT_PRINTF_DIR = ft_printf
LIBFT_DIR = libft
FT_PRINTF_LIB = $(FT_PRINTF_DIR)/libftprintf.a
LIBFT_LIB = $(LIBFT_DIR)/libft.a

########## VARIABLES ##########

SRC_CLIENT = client.c 
SRC_SERVER = server.c

OBJ_CLIENT = $(SRC_CLIENT:.c=.o)
OBJ_SERVER = $(SRC_SERVER:.c=.o)

SRC_CLIENT_BONUS = client_bonus.c
SRC_SERVER_BONUS = server_bonus.c

OBJ_CLIENT_BONUS = $(SRC_CLIENT_BONUS:.c=.o)
OBJ_SERVER_BONUS = $(SRC_SERVER_BONUS:.c=.o)

########## RULES ##########

all: $(CLIENT) $(SERVER) 

$(CLIENT): $(OBJ_CLIENT) $(FT_PRINTF_LIB) $(LIBFT_LIB) 
	$(CC) $(CFLAGS) $(OBJ_CLIENT) $(FT_PRINTF_LIB) $(LIBFT_LIB) -o $(CLIENT)

$(SERVER): $(OBJ_SERVER) $(FT_PRINTF_LIB) $(LIBFT_LIB) 
	$(CC) $(CFLAGS) $(OBJ_SERVER) $(FT_PRINTF_LIB) $(LIBFT_LIB) -o $(SERVER)

bonus: $(CLIENT_BONUS) $(SERVER_BONUS) 

$(CLIENT_BONUS): $(OBJ_CLIENT_BONUS) $(FT_PRINTF_LIB) $(LIBFT_LIB) 
	$(CC) $(CFLAGS) $(OBJ_CLIENT_BONUS) $(FT_PRINTF_LIB) $(LIBFT_LIB) \
		-o $(CLIENT_BONUS)

$(SERVER_BONUS): $(OBJ_SERVER_BONUS) $(FT_PRINTF_LIB) $(LIBFT_LIB) 
	$(CC) $(CFLAGS) $(OBJ_SERVER_BONUS) $(FT_PRINTF_LIB) $(LIBFT_LIB) \
		-o $(SERVER_BONUS)


$(FT_PRINTF_LIB):
	$(MAKE) -C $(FT_PRINTF_DIR)

$(LIBFT_LIB):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -I. -I$(LIBFT_DIR) -I$(FT_PRINTF_DIR) -c $< -o $@

clean :
	rm -rf $(OBJ_CLIENT) $(OBJ_SERVER) $(OBJ_CLIENT_BONUS) $(OBJ_SERVER_BONUS)
	$(MAKE) -C $(FT_PRINTF_DIR) clean
	$(MAKE) -C $(LIBFT_DIR) clean

fclean : clean
	rm -rf $(CLIENT) $(SERVER) $(CLIENT_BONUS) $(SERVER_BONUS) $(OBJ_CLIENT) \
		$(OBJ_SERVER) $(OBJ_CLIENT_BONUS) $(OBJ_SERVER_BONUS)
	$(MAKE) -C $(FT_PRINTF_DIR) fclean
	$(MAKE) -C $(LIBFT_DIR) fclean

re : fclean all

.PHONY: clean fclean re all bonus
