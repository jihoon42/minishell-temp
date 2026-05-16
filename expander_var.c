/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_var.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:46 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_var_name(const char *str, int *len)
{
	int	i;

	i = 0;
	if (str[i] == '?')
	{
		*len = 1;
		return (ft_strndup(str, 1));
	}
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
		i++;
	*len = i;
	if (i == 0)
		return (NULL);
	return (ft_strndup(str, i));
}

static char	*lookup_var(char *name, t_shell *shell)
{
	char	*val;

	if (!name)
		return (ft_strdup("$"));
	if (ft_strcmp(name, "?") == 0)
		return (ft_itoa(shell->exit_status));
	val = env_get(shell->env, name);
	if (val)
		return (ft_strdup(val));
	return (ft_strdup(""));
}

char	*expand_dollar(const char *str, int *i, t_shell *shell)
{
	char	*name;
	char	*val;
	int		len;

	(*i)++;
	if (!str[*i] || ft_isspace(str[*i]))
		return (ft_strdup("$"));
	name = get_var_name(str + *i, &len);
	val = lookup_var(name, shell);
	*i += len;
	free(name);
	return (val);
}
