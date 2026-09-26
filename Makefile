# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: asadik <asadik@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/12 13:53:32 by flaltens          #+#    #+#              #
#    Updated: 2026/09/22 12:36:46 by asadik           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS = main.c builtins.c output_main.c check_rd.c cmd.c final_run.c heredoc.c heredoc_utils.c make_args_env.c output_main_misc_utils.c piping_utils.c single_run.c check_rd_exit.c builtin_utils.c ft_export.c ft_export_no_args.c export_utils.c ft_env.c ft_pwd.c ft_unset.c ft_echo.c ft_cd.c ft_exit.c signal.c main_helpers.c main_helpers_2.c bc_utils.c main_ext.c single_run_utils.c parsing_input_check.c parsing_pipe_check.c parsing_quote_check.c parsing_rd_check.c status_expand.c quote_utils.c expand.c expand_utils.c tokenizer.c tokenizer_utils.c tokenizer_utils_2.c tokenizer_utils_3.c tokenizer_utils_4.c t_data_utils.c path_utils.c heredoc_utils2.c heredoc_utils3.c add_tokens_utils.c parse_words_utils.c ft_cd_utils.c

OBJS = $(SRCS:.c=.o)

LIBFTOBJS = ./libft/ft_all_is.o ./libft/ft_atoi.o ./libft/ft_calloc.o ./libft/ft_fd.o ./libft/ft_itoa.o ./libft/ft_mem.o ./libft/ft_memset_bzero.o ./libft/ft_split.o ./libft/ft_strdup.o ./libft/ft_striteri.o ./libft/ft_strjoin.o ./libft/ft_strl.o ./libft/ft_strlen.o ./libft/ft_strmapi.o ./libft/ft_strn.o ./libft/ft_str_r_chr.o ./libft/ft_strtrim.o ./libft/ft_substr.o ./libft/ft_to.o ./libft/ft_lstnew_bonus.o ./libft/ft_lstadd_back_bonus.o ./libft/ft_lstsize_bonus.o ./libft/ft_lstlast_bonus.o ./libft/ft_lstadd_front_bonus.o ./libft/ft_lstdelone_bonus.o ./libft/ft_lstclear_bonus.o ./libft/ft_lstiter_bonus.o ./libft/ft_printf/ft_printf.o ./libft/ft_printf/ft_print_hex.o ./libft/ft_printf/ft_print_int.o ./libft/ft_printf/ft_print_ptr.o ./libft/ft_printf/ft_print_str.o ./libft/ft_printf/ft_print_uint.o ./libft/ft_printf/ft_write_char.o

LIBFT = ./libft/libft.a

CC = cc
RM = rm -f
CFLAGS = -Wall -Wextra -Werror -g

NAME = minishell

all:	$(NAME)

$(NAME): $(OBJS) minishell.h ms_parsing.h libft/libft.h $(LIBFT)
	$(CC) $(CFLAGS) -lreadline $(OBJS) ./libft/libft.a ./libft/ft_printf/libftprintf.a -o $(NAME)

$(LIBFT): $(LIBFTOBJS)
	$(MAKE) -C libft bonus

clean:
	$(RM) $(OBJS)
	$(MAKE) -C libft clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C libft fclean_bonus

re:	fclean $(NAME)

.PHONY: all clean fclean re
