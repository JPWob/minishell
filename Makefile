
# ================================================
# 📁 directories
# ================================================

SRC_DIR         := src
FUNCTIONS_DIR   := $(SRC_DIR)/functions
SIGNAL_DIR      := $(SRC_DIR)/signals
HEREDOC_DIR     := $(SRC_DIR)/heredoc
PARSING_DIR     := $(SRC_DIR)/parsing
AST_EXEC_DIR    := $(SRC_DIR)/ast_execution
HELPER_DIR      := $(SRC_DIR)/helper
OBJ_DIR         := obj
LIBFT_DIR       := libft

# ================================================
# 📁 program and library names
# ================================================

NAME        := minishell
LIBFT       := $(LIBFT_DIR)/libft.a

# ================================================
# 🛠️ compiler settings
# ================================================

CC          := cc
CFLAGS      := -Wall -Wextra -Werror -g -I. -Ilibft -Iinclude
LDFLAGS     := -lreadline

# ================================================
# 📁 sources
# ================================================

SRCS            := main \
				   \
                   2.1_tokenize \
                   2.2_expand_token \
				   2.3_exit_status \
                   2.4_type_tokens \
                   2.5_build_ast \
				   \
				   error \
				   free \
                   utils_ast \
				   utils_token \
				   utils_env \
				   utils_exec \
				   wait \
				   \
                   exec \
                   redirect \
                   \
                   function_handler \
                   cd \
                   echo \
                   env \
                   exit \
                   export \
				   export_utils \
                   pwd \
                   unset \
                   \
                   signals \
                   signals_handler \
                   signals_heredoc \
                   \
                    heredoc\

# source paths
SRCS            := $(addprefix $(SRC_DIR)/, $(SRCS:=.c))
OBJS            := $(addprefix $(OBJ_DIR)/, $(notdir $(SRCS:.c=.o)))

# ================================================
# Colors
# ================================================

RED             := \033[0;31m
GREEN           := \033[0;32m
YELLOW          := \033[0;33m
BLUE            := \033[0;34m
PURPLE          := \033[0;35m
CYAN            := \033[0;36m
WHITE           := \033[0;37m
RESET           := \033[0m

# ================================================
# 🔨 build instructions
# ================================================

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LDFLAGS) -o $@
	@echo "$(GREEN)✅ $(NAME) created successfully!$(RESET)"

# ================================================
# 📦 libft build
# ================================================

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR) --silent
	@echo "$(BLUE)📚 Libft compiled successfully!$(RESET)"

# ================================================
# 🔄 object file rules
# ================================================

$(OBJ_DIR):
	@mkdir -p $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(YELLOW)🔧 compiling: $<$(RESET)"

$(OBJ_DIR)/%.o: $(FUNCTIONS_DIR)/%.c | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(YELLOW)🔧 compiling: $< [functions]$(RESET)"

$(OBJ_DIR)/%.o: $(SIGNAL_DIR)/%.c | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(YELLOW)🔧 compiling: $< [signals]$(RESET)"

$(OBJ_DIR)/%.o: $(HEREDOC_DIR)/%.c | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(YELLOW)🔧 compiling: $< [heredoc]$(RESET)"

$(OBJ_DIR)/%.o: $(PARSING_DIR)/%.c | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(YELLOW)🔧 compiling: $< [parsing]$(RESET)"

$(OBJ_DIR)/%.o: $(AST_EXEC_DIR)/%.c | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(YELLOW)🔧 compiling: $< [ast_execution]$(RESET)"

$(OBJ_DIR)/%.o: $(HELPER_DIR)/%.c | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(YELLOW)🔧 compiling: $< [helper]$(RESET)"

# ================================================
# 🧹 cleaning
# ================================================

clean:
	@rm -rf $(OBJ_DIR)
	@make -C $(dir $(LIBFT)) clean --silent
	@echo "$(GREEN)🧹 object files removed!$(RESET)"

fclean: clean
	@rm -f $(NAME)
	@make -C $(dir $(LIBFT)) fclean --silent
	@echo "$(GREEN)🔥 Complete cleanup!$(RESET)"

re: fclean all

# ================================================
# 🚨 phony targets
# ================================================

.PHONY: all clean fclean re debug test norm help
