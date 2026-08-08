# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mayu0115 <mayu0115@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/12 18:10:11 by mayu0115          #+#    #+#              #
#    Updated: 2025/08/02 18:25:28 by mayu0115         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

SRCS_DIR = srcs
INCS_DIR = includes
OBJS_DIR = objs

VPATH = $(SRCS_DIR)

CFLAGS += -I$(INCS_DIR)

SRCS_FILES =    actions.c \
                destroy.c \
                init.c \
				monitor.c \
                philo.c \
                simulation.c \
                utils_lib.c \
				utils_philo.c

OBJS = $(addprefix $(OBJS_DIR)/, $(SRCS_FILES:.c=.o))

RM = rm -f

all: $(NAME)

$(NAME): $(OBJS_DIR) $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

$(OBJS_DIR):
	mkdir -p $(OBJS_DIR)

$(OBJS_DIR)/%.o: %.c $(INCS_DIR)/philo.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) -r $(OBJS_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
