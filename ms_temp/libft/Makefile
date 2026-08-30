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

SRCS = ft_all_is.c ft_atoi.c ft_calloc.c ft_fd.c ft_itoa.c ft_mem.c ft_memset_bzero.c ft_split.c ft_strdup.c ft_striteri.c ft_strjoin.c ft_strl.c ft_strlen.c ft_strmapi.c ft_strn.c ft_str_r_chr.c ft_strtrim.c ft_substr.c ft_to.c

SRCS_BONUS = ft_lstnew_bonus.c ft_lstadd_back_bonus.c ft_lstsize_bonus.c ft_lstlast_bonus.c ft_lstadd_front_bonus.c ft_lstdelone_bonus.c ft_lstclear_bonus.c ft_lstiter_bonus.c

OBJS = $(SRCS:.c=.o)

OBJS_BONUS = $(SRCS_BONUS:.c=.o)

BONUS_CHECK = .bonus_check_against_recompiling

FTPRINTFOBJS = ./ft_printf/ft_printf.o ./ft_printf/ft_print_hex.o ./ft_printf/ft_print_int.o ./ft_printf/ft_print_ptr.o ./ft_printf/ft_print_str.o ./ft_printf/ft_print_uint.o ./ft_printf/ft_write_char.o

FTPRINTF = ./ft_printf/libftprintf.a

CC = cc
RM = rm -f
CFLAGS = -Wall -Wextra -Werror

NAME =	libft.a

all:	$(NAME)

$(NAME): $(OBJS) libft.h $(FTPRINTF)
	ar rcs $(NAME) $(OBJS)

$(FTPRINTF): $(FTPRINTFOBJS)
	$(MAKE) -C ft_printf

bonus: $(BONUS_CHECK)

$(BONUS_CHECK): $(OBJS) $(OBJS_BONUS) libft.h $(FTPRINTF)
	touch $(BONUS_CHECK)
	ar rcs $(NAME) $(OBJS) $(OBJS_BONUS)

clean: 
	$(RM) $(OBJS) $(OBJS_BONUS)
	$(MAKE) -C ft_printf clean
	
fclean:	clean
	$(RM) $(NAME)
	$(MAKE) -C ft_printf fclean

re:	fclean $(NAME)

fclean_bonus: fclean
	$(RM) $(BONUS_CHECK)

.PHONY:	bonus all clean fclean re fclean_bonus
