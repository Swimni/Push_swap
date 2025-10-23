# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nguinot- <nguinot-@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/19 14:49:44 by nguinot-          #+#    #+#              #
#    Updated: 2025/10/23 18:33:48 by nguinot-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap
CHECKER = checker

CC = cc
CFLAGS = -Wall -Werror -Wextra -I includes
RM = rm -f

SRC_DIR = src

SRCS = algo_turk.c costs.c main.c operations.c operations2.c operations3.c \
parser.c sort.c sort1.c utils.c utils2.c utilscost.c costsperform.c \
push_swap.c utils3.c median.c libft.c ft_split.c gnl_bonus.c gnlutils_bonus.c

OBJS = $(addprefix $(SRC_DIR)/,$(SRCS:.c=.o))

BONUS_SRCS = algo_turk.c costs.c operations.c operations2.c \
operations3.c parser.c sort.c sort1.c utils.c \
utils2.c utilscost.c costsperform.c push_swap.c \
utils3.c median.c checker_bonus.c gnl_bonus.c gnlutils_bonus.c \
ft_split.c bonusoperations_bonus.c bonusoperations2_bonus.c \
bonusoperations3_bonus.c libft.c

BONUS_OBJS = $(addprefix $(SRC_DIR)/,$(BONUS_SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

bonus: $(CHECKER) $(NAME)

$(CHECKER): $(BONUS_OBJS)
	$(CC) $(CFLAGS) -o $(CHECKER) $(BONUS_OBJS)

clean:
	$(RM) $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(RM) $(NAME) $(CHECKER)

re: fclean all

.PHONY: all bonus clean fclean re

