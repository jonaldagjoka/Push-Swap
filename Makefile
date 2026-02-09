# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jgjoka <jgjoka@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/09 17:17:44 by jgjoka            #+#    #+#              #
#    Updated: 2025/12/15 19:19:17 by jgjoka           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = main.c \
       parse_args.c \
       validate_input.c \
       error.c \
       build_stack.c \
       stack_utils.c \
       stack_ops_basic.c \
       stack_ops_rotate.c \
       stack_ops_reverse.c \
       op_swap.c \
       op_push.c \
       op_rotate.c \
       op_reverse.c \
       print_op.c \
       compute_disorder.c \
       bench_output.c \
       simple.c \
       medium.c \
       complex.c \
       adaptive.c \
       ft_atoi.c \
       ft_strlen.c \
       ft_isdigit.c \
       helpers.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h parse.h stack.h operations.h bench.h algo_simple.h algo_medium.h algo_complex.h algo_adaptive.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re