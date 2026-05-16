/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:51 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_env	*create_env_node(char *envp_entry)
{
	t_env	*node;
	char	*eq;

	node = (t_env *)malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	eq = ft_strchr(envp_entry, '=');
	if (!eq)
	{
		free(node);
		return (NULL);
	}
	node->key = ft_strndup(envp_entry, eq - envp_entry);
	node->value = ft_strdup(eq + 1);
	node->next = NULL;
	if (!node->key || !node->value)
	{
		free(node->key);
		free(node->value);
		free(node);
		return (NULL);
	}
	return (node);
}

static t_env	*env_init_list(char **envp)
{
	t_env	*head;
	t_env	*cur;
	t_env	*node;
	int		i;

	head = NULL;
	cur = NULL;
	i = 0;
	while (envp[i])
	{
		node = create_env_node(envp[i]);
		if (node)
		{
			if (!head)
				head = node;
			else
				cur->next = node;
			cur = node;
		}
		i++;
	}
	return (head);
}

int	init_shell(t_shell *shell, char **envp)
{
	shell->env = env_init_list(envp);
	shell->exit_status = 0;
	shell->is_interactive = isatty(STDIN_FILENO);
	g_signal = 0;
	return (0);
}
