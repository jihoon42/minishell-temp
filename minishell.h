/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:57:03 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <signal.h>
# include <dirent.h>
# include <termios.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "libft/libft.h"

# define PROMPT "minishell$ "

extern int	g_signal;

typedef enum e_token_type
{
	TK_WORD,
	TK_PIPE,
	TK_REDIR_IN,
	TK_REDIR_OUT,
	TK_HEREDOC,
	TK_APPEND,
	TK_EOF
}	t_token_type;

typedef struct s_token
{
	t_token_type	type;
	char			*value;
	struct s_token	*next;
}	t_token;

typedef enum e_node_type
{
	NODE_CMD,
	NODE_PIPE
}	t_node_type;

typedef enum e_redir_type
{
	REDIR_IN,
	REDIR_OUT,
	REDIR_HEREDOC,
	REDIR_APPEND
}	t_redir_type;

typedef struct s_redir
{
	t_redir_type	type;
	char			*file;
	struct s_redir	*next;
}	t_redir;

typedef struct s_cmd
{
	char			**argv;
	int				argc;
	t_redir			*redirs;
}	t_cmd;

typedef struct s_ast
{
	t_node_type		type;
	t_cmd			*cmd;
	struct s_ast	*left;
	struct s_ast	*right;
}	t_ast;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_shell
{
	t_env			*env;
	int				exit_status;
	int				is_interactive;
}	t_shell;

/* main.c */
int		init_shell(t_shell *shell, char **envp);

/* lexer */
t_token	*tokenize(char *input);
void	free_tokens(t_token *tokens);
t_token	*new_token(t_token_type type, char *value);
void	token_append(t_token **head, t_token **tail, t_token *tok);
int		is_metachar(char c);
int		skip_spaces(char *input, int i);
int		read_word(char *input, int i, t_token **head, t_token **tail);

/* parser */
t_ast	*parse(t_token *tokens);
void	free_ast(t_ast *node);
void	free_cmd(t_cmd *cmd);
t_ast	*create_pipe_node(t_ast *left, t_ast *right);
t_ast	*create_cmd_node(t_cmd *cmd);
t_cmd	*parse_cmd(t_token **cur);

/* expander */
char	*expand_vars(char *str, t_shell *shell);
void	expand_ast(t_ast *node, t_shell *shell);
char	*expand_dollar(const char *str, int *i, t_shell *shell);
char	*expand_single_quote(const char *str, int *i);
char	*expand_double_quote(const char *str, int *i, t_shell *shell);

/* executor */
int		execute_ast(t_ast *node, t_shell *shell);
int		exec_pipeline(t_ast *node, t_shell *shell);
void	exec_child_cmd(t_cmd *cmd, t_shell *shell);
int		exec_builtin(t_cmd *cmd, t_shell *shell);
int		apply_redirections(t_redir *redir);
int		collect_heredocs(t_ast *node);
char	*resolve_path(char *cmd, t_env *env);
char	**env_to_array(t_env *env);
void	free_array(char **arr);
int		is_builtin(char *cmd);

/* builtins */
int		builtin_echo(t_cmd *cmd);
int		builtin_cd(t_cmd *cmd, t_shell *shell);
int		builtin_pwd(void);
int		builtin_export(t_cmd *cmd, t_shell *shell);
int		builtin_unset(t_cmd *cmd, t_shell *shell);
int		builtin_env(t_shell *shell);
int		builtin_exit(t_cmd *cmd, t_shell *shell);

/* environment */
t_env	*env_init(char **envp);
char	*env_get(t_env *env, char *key);
int		env_set(t_env **env, char *key, char *value);
void	env_free(t_env *env);

/* signals */
void	setup_signals(void);
void	setup_signals_child(void);
void	setup_signals_ignore(void);
void	disable_echoctl(void);
void	restore_terminal(void);

/* utils */
void	*safe_malloc(size_t size);
void	free_split(char **split);

#endif
