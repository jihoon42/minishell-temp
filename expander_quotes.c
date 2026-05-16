/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_quotes.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:44 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*expand_single_quote(const char *str, int *i)
{
	int		start;
	char	*content;

	(*i)++;
	start = *i;
	while (str[*i] && str[*i] != '\'')
		(*i)++;
	content = ft_strndup(str + start, *i - start);
	if (str[*i] == '\'')
		(*i)++;
	return (content);
}

char	*expand_double_quote(const char *str, int *i, t_shell *shell)
{
	char	*result;
	char	*tmp;

	(*i)++;
	result = ft_strdup("");
	while (str[*i] && str[*i] != '"')
	{
		if (str[*i] == '$')
		{
			tmp = expand_dollar(str, i, shell);
			result = ft_strjoin_both(result, tmp);
		}
		else
		{
			tmp = ft_char_to_str(str[*i]);
			result = ft_strjoin_both(result, tmp);
			(*i)++;
		}
	}
	if (str[*i] == '"')
		(*i)++;
	return (result);
}
