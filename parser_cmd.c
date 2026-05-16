/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:57:05 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_redir_type	get_redir_type(t_token_type type)
{
	if (type == TK_REDIR_IN)
		return (REDIR_IN);
	else if (type == TK_REDIR_OUT)
		return (REDIR_OUT);
	else if (type == TK_HEREDOC)
		return (REDIR_HEREDOC);
	return (REDIR_APPEND);
}

static void	append_redir(t_cmd *cmd, t_redir *redir)
{
	t_redir	*last;

	if (!cmd->redirs)
		cmd->redirs = redir;
	else
	{
		last = cmd->redirs;
		while (last->next)
			last = last->next;
		last->next = redir;
	}
}

static int	add_redir(t_cmd *cmd, t_token **cur)
{
	t_redir	*redir;

	redir = (t_redir *)malloc(sizeof(t_redir));
	if (!redir)
		return (0);
	redir->type = get_redir_type((*cur)->type);
	*cur = (*cur)->next;
	if (!*cur || (*cur)->type != TK_WORD)
	{
		free(redir);
		return (0);
	}
	redir->file = ft_strdup((*cur)->value);
	redir->next = NULL;
	append_redir(cmd, redir);
	*cur = (*cur)->next;
	return (1);
}

static int	add_arg(t_cmd *cmd, t_token **cur)
{
	char	**new_argv;
	int		i;

	new_argv = (char **)malloc(sizeof(char *) * (cmd->argc + 2));
	if (!new_argv)
		return (0);
	i = 0;
	while (i < cmd->argc)
	{
		new_argv[i] = cmd->argv[i];
		i++;
	}
	new_argv[cmd->argc] = ft_strdup((*cur)->value);
	new_argv[cmd->argc + 1] = NULL;
	free(cmd->argv);
	cmd->argv = new_argv;
	cmd->argc++;
	*cur = (*cur)->next;
	return (1);
}

t_cmd	*parse_cmd(t_token **cur)
{
	t_cmd	*cmd;

	cmd = (t_cmd *)malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->argv = NULL;
	cmd->argc = 0;
	cmd->redirs = NULL;
	while (*cur && (*cur)->type != TK_PIPE)
	{
		if ((*cur)->type >= TK_REDIR_IN && (*cur)->type <= TK_APPEND)
		{
			if (!add_redir(cmd, cur))
				return (free_cmd(cmd), NULL);
		}
		else if (!add_arg(cmd, cur))
			return (free_cmd(cmd), NULL);
	}
	return (cmd);
}
