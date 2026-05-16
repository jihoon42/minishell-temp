/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:58 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	read_pipe(char *input, int i, t_token **head, t_token **tail)
{
	t_token	*tok;

	(void)input;
	tok = new_token(TK_PIPE, ft_strdup("|"));
	token_append(head, tail, tok);
	return (i + 1);
}

static int	read_redir_in(char *input, int i, t_token **head, t_token **tail)
{
	t_token	*tok;

	if (input[i + 1] == '<')
	{
		tok = new_token(TK_HEREDOC, ft_strdup("<<"));
		token_append(head, tail, tok);
		return (i + 2);
	}
	tok = new_token(TK_REDIR_IN, ft_strdup("<"));
	token_append(head, tail, tok);
	return (i + 1);
}

static int	read_redir_out(char *input, int i, t_token **head, t_token **tail)
{
	t_token	*tok;

	if (input[i + 1] == '>')
	{
		tok = new_token(TK_APPEND, ft_strdup(">>"));
		token_append(head, tail, tok);
		return (i + 2);
	}
	tok = new_token(TK_REDIR_OUT, ft_strdup(">"));
	token_append(head, tail, tok);
	return (i + 1);
}

static int	process_char(char *input, int i, t_token **head, t_token **tail)
{
	if (input[i] == '|')
		return (read_pipe(input, i, head, tail));
	else if (input[i] == '<')
		return (read_redir_in(input, i, head, tail));
	else if (input[i] == '>')
		return (read_redir_out(input, i, head, tail));
	else
		return (read_word(input, i, head, tail));
}

t_token	*tokenize(char *input)
{
	t_token	*head;
	t_token	*tail;
	int		i;

	head = NULL;
	tail = NULL;
	i = 0;
	while (input[i])
	{
		i = skip_spaces(input, i);
		if (!input[i])
			break ;
		i = process_char(input, i, &head, &tail);
	}
	return (head);
}
