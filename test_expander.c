/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_expander.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:57:26 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	test_expand(char *input, t_shell *shell)
{
	char	*result;

	result = expand_vars(input, shell);
	printf("  \"%s\" -> \"%s\"\n", input, result);
	free(result);
}

static t_env	*make_env(char *key, char *val, t_env *next)
{
	t_env	*node;

	node = malloc(sizeof(t_env));
	node->key = ft_strdup(key);
	node->value = ft_strdup(val);
	node->next = next;
	return (node);
}

int	main(void)
{
	t_shell	shell;

	shell.env = make_env("USER", "jihkim",
			make_env("HOME", "/Users/jihkim", NULL));
	shell.is_interactive = 1;
	shell.exit_status = 42;
	printf("=== Expander Tests ===\n");
	test_expand("hello", &shell);
	test_expand("$HOME", &shell);
	test_expand("'$HOME'", &shell);
	test_expand("\"$HOME\"", &shell);
	test_expand("$?", &shell);
	test_expand("$NONEXIST", &shell);
	test_expand("a\"b\"c", &shell);
	test_expand("'single'\"double\"", &shell);
	test_expand("$HOME/$USER", &shell);
	test_expand("\"$HOME\"'$HOME'", &shell);
	test_expand("$", &shell);
	test_expand("$$", &shell);
	env_free(shell.env);
	return (0);
}
