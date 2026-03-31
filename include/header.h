/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   header.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpaselt <jpaselt@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 13:48:05 by maeglin           #+#    #+#             */
/*   Updated: 2026/03/31 21:39:45 by jpaselt          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEADER_H
# define HEADER_H

# include "../libft/include/libft.h"
# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>

// Global signal status
extern int			g_exit_status;

// Node types enum
typedef enum e_node_type
{
	NODE_CMD,
	NODE_PIPE,
	NODE_REDIR_IN,
	NODE_REDIR_OUT,
	NODE_REDIR_APPEND,
	NODE_HEREDOC,
	NODE_FILENAME,
}					t_node_type;

// Environment variables
typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}					t_env;

// Redirections
typedef struct s_red
{
	int				type;
	char			*filename;
	char			*temp_file;
	int				fd_del;
	struct s_red	*next;
}					t_red;

// Abstract Syntax Tree
typedef struct s_ast
{
	int				type;
	char			**argv;
	t_red			*redirections;
	struct s_ast	*left;
	struct s_ast	*right;
}					t_ast;

// Shell state
typedef struct s_shell
{
	t_env			*env;
	t_ast			*ast;
}					t_shell;

// Tokens for parsing
typedef struct s_tokens
{
	int				type;
	char			quote;
	int				len;
	char			*token;
	int				fd;
	struct s_tokens	*next;
	struct s_tokens	*prev;
}					t_tokens;

// === FUNCTION DECLARATIONS ===

// main
int					main(int argc, char **argv, char **envp);
t_shell				*prepare_shell(int argc, char **argv, char **envp);
void				handle_input(char *input, t_shell *shell);

// tokenize
void				tokenize(char *input, t_tokens *head, t_shell *shell);
int					quoted_token(char *input, t_tokens *current, int i);
int					unquoted_token(char *input, t_tokens *current, int i);
int					check_meta_char(t_tokens **current, char *input, int i);
void				dynamic_token(t_tokens *current, char *str);

// expand token
void				expand_token(t_tokens *current, t_shell *shell);
int					find_var(t_tokens *current, t_shell *shell, size_t i);
void				no_var_found(t_tokens *current, size_t start, int len,
						size_t *i);
void				var_found(t_tokens *current, size_t start, size_t *i,
						t_env *temp);
size_t				get_var_len(t_tokens *current, size_t *i);

// Token typing and syntax
void				type_tokens(t_tokens *head);
void				is_word_token(t_tokens *temp);
int					check_syntax(t_tokens *head);

// expand_exit status
size_t				expand_exit_status(t_tokens *current, size_t i);
void				cpy_after(char *new_to, t_tokens *current, size_t i,
						size_t status_len);
void				copy_before_dollar(char *new_token, t_tokens *current,
						size_t i);

// AST building
t_ast				*build_ast(t_tokens *token, t_shell *shell);
t_ast				*build_ast_cmd(t_tokens *token, t_shell *shell);
t_red				*build_list_redirections(t_tokens *token, t_shell *shell);	
char				**build_argv(t_tokens *token);
int					count_argc(t_tokens *token);

// Execution
void				exec(t_ast *ast, t_shell *shell, int in_child);
void				exec_pipe(t_ast *node, t_shell *shell);
void				exec_cmd(t_ast *node, t_shell *shell, int in_child);
char				*get_path(char *cmd, t_shell *shell);
void				restore_std_fds(int saved_stdin, int saved_stdout);

// Redirections
int					redirect(t_red *red_head);
int					check_access(const char *filename);
int					handle_infile(t_red *red);
int					handle_outfile(t_red *red);

// error
void				error_execve(const char *path, t_shell *shell);
int					check_access(const char *filename);
void				error_cmd(char *cmd, t_shell *shell, char **path);
void				error_path(char *cmd, t_shell *shell);
int					error_syntax(void);

// free
void				clean_free(t_shell *shell);
void				free_token_list(t_tokens *token);
void				free_env(t_env *env);
void				free_redirections(t_red *red);
void				free_ast(t_ast *ast);

// wait
void				wait_and_status(int pid);

// utils_ast
void				add_red_node(t_red **head, t_tokens *to, int fd);
t_ast				*new_ast_node(int type);
t_tokens			*getlast_token(t_tokens *head);
t_red				*getlast_red(t_red *head);

// utils_env
t_env				*create_env_list(char **envp);
t_env				*new_env_node(char *envp);
void				add_env_node(t_env **env, t_env *node);

// utils_exec
pid_t				do_fork(void);
void				do_close(int *fd);
char				*join_key_value(const char *key, const char *value);
char				**list_to_array(t_env *env);

// utils_token
t_tokens			*new_token_node(void);
t_tokens			*add_token(t_tokens *current);
int					is_meta_char(char *input, char *tmp, int i);

// functions-export_utils
char				*get_env_value(t_env *env_list, const char *key);
void				set_env_value(t_env **env_list, char *key, char *value);
t_env				*find_env_node(t_env *env_list, char *key);
t_env				*create_env_node(char *key, char *value);

// Heredoc
int					heredoc(char *limiter, t_shell *shell, t_tokens *to_list);

// Built-in commands (CONSISTENT SIGNATURES!)
// int			is_builtin(char **argv);
int					is_bi_function(char **argv);
int					execute_builtin(char **argv, t_shell *shell);
int					bi_cd(char **argv, t_env **env_list);
int					bi_echo(char **argv, t_env *env_list);
int					bi_env(char **argv, t_env *env_list);
int					bi_exit(char **argv, t_shell *shell);
int					bi_export(char **argv, t_env **env_list);
int					bi_pwd(char **argv, t_env *env_list);
int					bi_unset(char **argv, t_env **env_list);

// Signal handling
// Signal setup functions
void				setup_signals_default(void);
void				setup_signals_noninteractive(void);
void				setup_signals_interactive(void);
void				setup_signals_heredoc(void);
void				setup_signals_heredoc_child(void);

// Signal handlers
int					setup_signal_action(int signum, void (*handler)(int),
						int flags);
void				handle_sigint_interactive(int signum);
void				handle_sigint_heredoc(int signum);
void				handle_sigint_heredoc_child(int signum);
void				handle_sigquit_noninteractive(int signum);
void				handle_sigint_default(int signum);

// Memory management
void				free_token_list(t_tokens *token);
void				free_env(t_env *env);
void				free_redirections(t_red *red);
void				free_ast(t_ast *ast);

// Debug functions (optional)
void				print_tokens(t_tokens *head);
void				print_ast(t_ast *ast, int depth, const char *side);

#endif

/* ************************************************************************** */
