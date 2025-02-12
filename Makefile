# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/12 15:10:42 by dibsejra          #+#    #+#              #
#    Updated: 2025/02/12 15:17:14 by dibsejra         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ---- Nom du programme ----
NAME        = push_swap

# ---- Compilateur et flags ----
CC          = cc
CFLAGS      = -Wall -Wextra -Werror

# ---- Headers ----
HEADERS     = push_swap.h

# ---- Dossiers ----
OBJ_DIR     = obj

# ---- Sources et Objets ----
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

# ---- Couleurs ----
GREEN       = \033[32m
RED         = \033[31m
RESET       = \033[0m

# ---- Règles principales ----
all: $(NAME)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(NAME): $(OBJ_DIR) $(OBJS)
	@echo "$(GREEN)[Édition des liens]$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)[Programme $(NAME) créé]$(RESET)"

# ---- Compilation des .o ----
$(OBJ_DIR)/%.o: %.c $(HEADERS)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(GREEN)Compilé :$(RESET) $<"

# ---- Nettoyage ----
clean:
	@echo "$(RED)[Suppression du dossier obj]$(RESET)"
	@rm -rf $(OBJ_DIR)

fclean: clean
	@echo "$(RED)[Suppression de $(NAME)]$(RESET)"
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re