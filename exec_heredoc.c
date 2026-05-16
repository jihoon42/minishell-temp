/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_heredoc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:28 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_heredoc_path(void)
{
	static int	idx;
	char		*num;
	char		*path;

	num = ft_itoa(idx++);
	path = ft_strjoin("/tmp/.minishell_heredoc_", num);
	free(num);
	return (path);
}

static int	write_heredoc(char *path, char *delim)
{
	int		fd;
	char	*line;

	fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (fd < 0)
		return (-1);
	while (1)
	{
		line = readline("> ");
		if (!line || ft_strcmp(line, delim) == 0)
		{
			free(line);
			break ;
		}
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
		free(line);
	}
	close(fd);
	return (0);
}

static int	process_one_heredoc(t_redir *redir)
{
	char	*path;

	path = get_heredoc_path();
	if (!path)
		return (-1);
	if (write_heredoc(path, redir->file) < 0)
	{
		free(path);
		return (-1);
	}
	free(redir->file);
	redir->file = path;
	return (0);
}

int	collect_heredocs(t_ast *node)
{
	t_redir	*redir;

	if (!node)
		return (0);
	if (node->type == NODE_PIPE)
	{
		if (collect_heredocs(node->left) < 0)
			return (-1);
		return (collect_heredocs(node->right));
	}
	if (!node->cmd)
		return (0);
	redir = node->cmd->redirs;
	while (redir)
	{
		if (redir->type == REDIR_HEREDOC)
		{
			if (process_one_heredoc(redir) < 0)
				return (-1);
		}
		redir = redir->next;
	}
	return (0);
}
