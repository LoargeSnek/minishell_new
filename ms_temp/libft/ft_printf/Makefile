# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/02 12:11:54 by flaltens          #+#    #+#              #
#    Updated: 2025/10/02 12:12:09 by flaltens         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS = ft_printf.c ft_print_hex.c ft_print_int.c ft_print_ptr.c ft_print_str.c ft_print_uint.c ft_write_char.c

OBJS = $(SRCS:.c=.o)

CC = cc
RM = rm -f
CFLAGS = -Wall -Wextra -Werror

NAME = libftprintf.a

all:	$(NAME)

$(NAME): $(OBJS) ft_printf.h
	ar rcs $(NAME) $(OBJS)

clean: 
	$(RM) $(OBJS)
	
fclean:	clean
	$(RM) $(NAME)

re:	fclean $(NAME)

.PHONY:	all clean fclean re
