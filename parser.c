/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:57:10 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_valid_start(t_token *tok)
{
	if (!tok)
		return (0);
	if (tok->type == TK_PIPE)
		return (0);
	return (1);
}

static t_ast	*parse_pipe_rhs(t_token **cur, t_ast *left)
{
	t_ast	*right;
	t_cmd	*cmd;

	*cur = (*cur)->next;
	if (!*cur || (*cur)->type == TK_PIPE)
	{
		free_ast(left);
		return (NULL);
	}
	cmd = parse_cmd(cur);
	right = create_cmd_node(cmd);
	if (!right)
	{
		free_ast(left);
		return (NULL);
	}
	return (create_pipe_node(left, right));
}

static t_ast	*parse_pipeline(t_token **cur)
{
	t_ast	*left;
	t_cmd	*cmd;

	cmd = parse_cmd(cur);
	left = create_cmd_node(cmd);
	if (!left)
		return (NULL);
	while (*cur && (*cur)->type == TK_PIPE)
	{
		left = parse_pipe_rhs(cur, left);
		if (!left)
			return (NULL);
	}
	return (left);
}

t_ast	*parse(t_token *tokens)
{
	t_token	*cur;

	if (!tokens)
		return (NULL);
	if (!is_valid_start(tokens))
	{
		ft_putstr_fd("minishell: syntax error\n", 2);
		return (NULL);
	}
	cur = tokens;
	return (parse_pipeline(&cur));
}
