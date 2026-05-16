/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_parser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:57:28 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_tokens(t_token *tok)
{
	while (tok)
	{
		printf("  [%d] \"%s\"\n", tok->type, tok->value);
		tok = tok->next;
	}
}

static void	print_ast(t_ast *node, int depth)
{
	int	i;

	if (!node)
		return ;
	i = 0;
	while (i < depth)
	{
		printf("  ");
		i++;
	}
	if (node->type == NODE_PIPE)
	{
		printf("PIPE\n");
		print_ast(node->left, depth + 1);
		print_ast(node->right, depth + 1);
	}
	else if (node->cmd)
	{
		printf("CMD: ");
		i = 0;
		while (i < node->cmd->argc)
		{
			printf("[%s] ", node->cmd->argv[i]);
			i++;
		}
		printf("\n");
	}
}

static void	test_input(char *input)
{
	t_token	*tokens;
	t_ast	*ast;

	printf("=== Input: \"%s\" ===\n", input);
	tokens = tokenize(input);
	printf("Tokens:\n");
	print_tokens(tokens);
	ast = parse(tokens);
	printf("AST:\n");
	print_ast(ast, 1);
	printf("\n");
	free_ast(ast);
	free_tokens(tokens);
}

int	main(void)
{
	test_input("echo hello world");
	test_input("cat < infile | grep foo | wc -l > outfile");
	test_input("echo \"hello world\" 'single'");
	test_input("echo $HOME");
	test_input("cat << EOF");
	test_input("ls >> output.txt");
	test_input("| invalid");
	test_input("");
	test_input("   ");
	test_input("echo \"nested 'quotes' here\"");
	return (0);
}
