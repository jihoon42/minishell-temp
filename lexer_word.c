/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:55 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	skip_single_quote(char *input, int i)
{
	i++;
	while (input[i] && input[i] != '\'')
		i++;
	if (input[i] == '\'')
		i++;
	return (i);
}

static int	skip_double_quote(char *input, int i)
{
	i++;
	while (input[i] && input[i] != '"')
		i++;
	if (input[i] == '"')
		i++;
	return (i);
}

static int	is_word_end(char c)
{
	if (!c || ft_isspace(c) || is_metachar(c))
		return (1);
	return (0);
}

int	read_word(char *input, int i, t_token **head, t_token **tail)
{
	int		start;
	char	*val;
	t_token	*tok;

	start = i;
	while (input[i] && !is_word_end(input[i]))
	{
		if (input[i] == '\'')
			i = skip_single_quote(input, i);
		else if (input[i] == '"')
			i = skip_double_quote(input, i);
		else
			i++;
	}
	val = ft_strndup(input + start, i - start);
	tok = new_token(TK_WORD, val);
	token_append(head, tail, tok);
	return (i);
}
