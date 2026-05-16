/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:33 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	child_left(t_ast *node, t_shell *shell, int *pfd)
{
	setup_signals_child();
	close(pfd[0]);
	dup2(pfd[1], STDOUT_FILENO);
	close(pfd[1]);
	if (node->type == NODE_CMD)
		exec_child_cmd(node->cmd, shell);
	else
		exit(execute_ast(node, shell));
}

static void	child_right(t_ast *node, t_shell *shell, int *pfd)
{
	setup_signals_child();
	close(pfd[1]);
	dup2(pfd[0], STDIN_FILENO);
	close(pfd[0]);
	if (node->type == NODE_CMD)
		exec_child_cmd(node->cmd, shell);
	else
		exit(execute_ast(node, shell));
}

static int	wait_children(pid_t left_pid, pid_t right_pid)
{
	int	status;
	int	ret;

	ret = 0;
	waitpid(left_pid, &status, 0);
	waitpid(right_pid, &status, 0);
	if (WIFEXITED(status))
		ret = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		ret = 128 + WTERMSIG(status);
	return (ret);
}

int	exec_pipeline(t_ast *node, t_shell *shell)
{
	int		pfd[2];
	pid_t	left_pid;
	pid_t	right_pid;
	int		ret;

	if (pipe(pfd) < 0)
		return (1);
	setup_signals_ignore();
	left_pid = fork();
	if (left_pid == 0)
		child_left(node->left, shell, pfd);
	right_pid = fork();
	if (right_pid == 0)
		child_right(node->right, shell, pfd);
	close(pfd[0]);
	close(pfd[1]);
	ret = wait_children(left_pid, right_pid);
	setup_signals();
	return (ret);
}
