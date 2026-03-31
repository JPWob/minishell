# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/11 12:18:30 by maeglin           #+#    #+#              #
#    Updated: 2025/09/10 16:36:14 by jpaselt          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ================================================
# 📁 program names
# ================================================
NAME = libft.a

# ================================================
# 🛠️ compiler settings
# ================================================
CC = cc
CFLAGS = -Wall -Wextra -Werror -I./include
AR = ar rcs

# ================================================
# 📚 source files
# ================================================
SRC =	ft_isalpha \
		ft_isdigit \
		ft_isalnum \
		ft_isascii \
		ft_isprint \
		ft_strlen \
		ft_memset \
		ft_bzero \
		ft_memcpy \
		ft_memmove \
		ft_strlcpy \
		ft_strcpy \
		ft_strlcat \
		ft_strcat \
		ft_toupper \
		ft_tolower \
		ft_strchr \
		ft_strrchr \
		ft_strncmp \
		ft_strcmp \
		ft_memchr \
		ft_memcmp \
		ft_strnstr \
		ft_atoi \
		ft_calloc \
		ft_strdup \
		ft_strndup \
		ft_substr \
		ft_strjoin \
		ft_strtrim \
		ft_split \
		ft_itoa \
		ft_strmapi \
		ft_striteri \
		ft_putchar_fd \
		ft_putstr_fd \
		ft_putendl_fd \
		ft_putnbr_fd \
		ft_lstnew \
		ft_lstadd_front \
		ft_lstsize \
		ft_lstlast \
		ft_lstadd_back \
		ft_lstdelone \
		ft_lstclear \
		ft_lstiter \
		ft_lstmap \
		ft_printf \
		ft_printf_numbrs \
		ft_printf_chars \
		ft_fprintf \
		ft_fprintf_numbers \
		ft_fprintf_chars \
		get_next_line

# ================================================
# 📁 data structure
# ================================================
SRC_DIR = src
OBJ_DIR = obj

SRCS = $(addprefix $(SRC_DIR)/, $(addsuffix .c, $(SRC)))
OBJS = $(addprefix $(OBJ_DIR)/, $(addsuffix .o, $(SRC)))

# ================================================
# 🔨 build instructions
# ================================================
all: $(NAME)

$(NAME): $(OBJS)
	@$(AR) $(NAME) $(OBJS)

# ================================================
# 🔄 compiler instructions
# ================================================
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# ================================================
# 🧹 cleaning
# ================================================
clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

# ================================================
# 🚨 phony targets
# ================================================
.PHONY: all clean fclean re
