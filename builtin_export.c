/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:18 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_valid_identifier(char *str)
{
	int	i;

	if (!str || (!ft_isalpha(str[0]) && str[0] != '_'))
		return (0);
	i = 1;
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

static void	print_export_list(t_shell *shell)
{
	t_env	*cur;

	cur = shell->env;
	while (cur)
	{
		ft_putstr_fd("declare -x ", 1);
		ft_putstr_fd(cur->key, 1);
		if (cur->value)
		{
			ft_putstr_fd("=\"", 1);
			ft_putstr_fd(cur->value, 1);
			ft_putstr_fd("\"", 1);
		}
		write(1, "\n", 1);
		cur = cur->next;
	}
}

static int	export_one(char *arg, t_shell *shell)
{
	char	*eq;
	char	*key;

	if (!is_valid_identifier(arg))
	{
		ft_putstr_fd("minishell: export: `", 2);
		ft_putstr_fd(arg, 2);
		ft_putstr_fd("': not a valid identifier\n", 2);
		return (1);
	}
	eq = ft_strchr(arg, '=');
	if (!eq)
		return (0);
	key = ft_strndup(arg, eq - arg);
	env_set(&shell->env, key, eq + 1);
	free(key);
	return (0);
}

int	builtin_export(t_cmd *cmd, t_shell *shell)
{
	int	i;
	int	ret;

	if (cmd->argc == 1)
	{
		print_export_list(shell);
		return (0);
	}
	ret = 0;
	i = 1;
	while (i < cmd->argc)
	{
		if (export_one(cmd->argv[i], shell))
			ret = 1;
		i++;
	}
	return (ret);
}
