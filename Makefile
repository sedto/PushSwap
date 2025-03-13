# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/12 15:10:42 by dibsejra          #+#    #+#              #
#    Updated: 2025/03/13 13:05:54 by dibsejra         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = push_swap

CC          = cc
CFLAGS      = -Wall -Wextra -Werror

HEADERS     = push_swap.h

OBJ_DIR     = obj

SRCS        = errors.c \
              main.c \
              push.c \
              rev_rotate.c \
              rotate.c \
              sort_three.c \
              split.c \
              stack_init.c \
              stack_utils.c \
              swap.c \
              turk.c \
              turk1.c

OBJS        = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

# Colors
GREEN       = \033[32m
RED         = \033[31m
RESET       = \033[0m

all: $(NAME)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(NAME): $(OBJ_DIR) $(OBJS)
	@echo "$(GREEN)[Édition des liens]$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)[Programme $(NAME) créé]$(RESET)"

$(OBJ_DIR)/%.o: %.c $(HEADERS)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(GREEN)Compilé :$(RESET) $<"

clean:
	@echo "$(RED)[Suppression du dossier obj]$(RESET)"
	@rm -rf $(OBJ_DIR)

fclean: clean
	@echo "$(RED)[Suppression de $(NAME)]$(RESET)"
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re