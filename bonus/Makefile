# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/12 13:53:32 by flaltens          #+#    #+#              #
#    Updated: 2026/01/16 13:01:32 by flaltens         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS = main_bonus.c verify_files_bonus.c error_handler_bonus.c execute_bonus.c final_run_bonus.c

OBJS = $(SRCS:.c=.o)

LIBFTOBJS = ./libft/ft_all_is.o ./libft/ft_atoi.o ./libft/ft_calloc.o ./libft/ft_fd.o ./libft/ft_itoa.o ./libft/ft_mem.o ./libft/ft_memset_bzero.o ./libft/ft_split.o ./libft/ft_strdup.o ./libft/ft_striteri.o ./libft/ft_strjoin.o ./libft/ft_strl.o ./libft/ft_strlen.o ./libft/ft_strmapi.o ./libft/ft_strn.o ./libft/ft_str_r_chr.o ./libft/ft_strtrim.o ./libft/ft_substr.o ./libft/ft_to.o ./libft/ft_lstnew_bonus.o ./libft/ft_lstadd_back_bonus.o ./libft/ft_lstsize_bonus.o ./libft/ft_lstlast_bonus.o ./libft/ft_lstadd_front_bonus.o ./libft/ft_lstdelone_bonus.o ./libft/ft_lstclear_bonus.o ./libft/ft_lstiter_bonus.o ./libft/ft_lstmap_bonus.o ./libft/ft_printf/ft_printf.o ./libft/ft_printf/ft_print_hex.o ./libft/ft_printf/ft_print_int.o ./libft/ft_printf/ft_print_ptr.o ./libft/ft_printf/ft_print_str.o ./libft/ft_printf/ft_print_uint.o ./libft/ft_printf/ft_write_char.o

LIBFT = ./libft/libft.a

CC = cc
RM = rm -f
CFLAGS = -Wall -Werror -Wextra

NAME = pipex

all:	$(NAME)

bonus: all

$(NAME): $(OBJS) pipex_bonus.h $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) ./libft/libft.a ./libft/ft_printf/libftprintf.a -o $(NAME)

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
