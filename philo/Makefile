# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ronda <ronda@student.42tokyo.jp>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/03 14:06:37 by ronda             #+#    #+#              #
#    Updated: 2025/09/03 14:10:23 by ronda            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Executable file
NAME		= philo

# Source files
FILE_NAME	=	0_main/0_main.c \
				1_init/1_init.c \
				2_threads/2_threads.c \
				3_philos/3_philos.c \
				4_supervisor/4_supervisor.c \
				4_supervisor/supervisor_utils.c \
				5_utils/5_utils.c \
				5_utils/ft_atoi.c

SRCS		= $(addprefix srcs/, $(FILE_NAME))

# Object files
OBJS		= $(SRCS:.c=.o)

# Compiler
CC		= cc

# Flags (philo)
CFLAGS		= -Wall -Wextra -Werror -I includes
LFLAGS		= -Wall -Wextra -Werror
DEBUG		= -g -fsanitize=thread

ifeq ($(filter debug,$(MAKECMDGOALS)),debug)
	CFLAGS	+= $(DEBUG)
	LFLAGS	+= $(DEBUG)
endif

# Rules

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(LFLAGS) -o $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

debug: all

.PHONY: all clean fclean re debug