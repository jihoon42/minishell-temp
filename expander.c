/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:48 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*expand_unquoted(const char *str, int *i, t_shell *shell)
{
	char	*tmp;

	if (str[*i] == '$')
		return (expand_dollar(str, i, shell));
	tmp = ft_char_to_str(str[*i]);
	(*i)++;
	return (tmp);
}

char	*expand_vars(char *str, t_shell *shell)
{
	char	*result;
	char	*tmp;
	int		i;

	result = ft_strdup("");
	i = 0;
	while (str[i])
	{
		if (str[i] == '\'')
			tmp = expand_single_quote(str, &i);
		else if (str[i] == '"')
			tmp = expand_double_quote(str, &i, shell);
		else
			tmp = expand_unquoted(str, &i, shell);
		result = ft_strjoin_both(result, tmp);
	}
	return (result);
}

static void	expand_redir_list(t_redir *redir, t_shell *shell)
{
	char	*expanded;

	while (redir)
	{
		if (redir->type != REDIR_HEREDOC)
		{
			expanded = expand_vars(redir->file, shell);
			free(redir->file);
			redir->file = expanded;
		}
		redir = redir->next;
	}
}

void	expand_ast(t_ast *node, t_shell *shell)
{
	int		i;
	char	*expanded;

	if (!node)
		return ;
	if (node->type == NODE_PIPE)
	{
		expand_ast(node->left, shell);
		expand_ast(node->right, shell);
		return ;
	}
	if (!node->cmd)
		return ;
	i = 0;
	while (i < node->cmd->argc)
	{
		expanded = expand_vars(node->cmd->argv[i], shell);
		free(node->cmd->argv[i]);
		node->cmd->argv[i] = expanded;
		i++;
	}
	expand_redir_list(node->cmd->redirs, shell);
}
