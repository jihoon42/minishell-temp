/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:57:00 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal;

static void	process_line(char *line, t_shell *shell)
{
	t_token	*tokens;
	t_ast	*ast;

	tokens = tokenize(line);
	ast = parse(tokens);
	if (ast)
	{
		expand_ast(ast, shell);
		if (collect_heredocs(ast) == 0)
			shell->exit_status = execute_ast(ast, shell);
		free_ast(ast);
	}
	free_tokens(tokens);
}

static void	check_signal(t_shell *shell)
{
	if (g_signal)
	{
		shell->exit_status = 128 + g_signal;
		g_signal = 0;
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	char	*line;

	(void)argc;
	(void)argv;
	init_shell(&shell, envp);
	disable_echoctl();
	setup_signals();
	while (1)
	{
		line = readline(PROMPT);
		check_signal(&shell);
		if (!line)
			break ;
		if (*line)
			add_history(line);
		process_line(line, &shell);
		free(line);
	}
	write(1, "exit\n", 5);
	restore_terminal();
	return (shell.exit_status);
}
