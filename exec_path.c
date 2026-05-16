/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_path.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkim2 <jkim2@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 17:56:30 by jihkim            #+#    #+#             */
/*   Updated: 2026/05/16 18:02:42 by jkim2            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*try_path(char *dir, char *cmd)
{
	char	*tmp;
	char	*full;

	tmp = ft_strjoin(dir, "/");
	full = ft_strjoin_both(tmp, ft_strdup(cmd));
	if (access(full, X_OK) == 0)
		return (full);
	free(full);
	return (NULL);
}

static char	*search_in_path(char *cmd, char *path_val)
{
	char	**dirs;
	char	*result;
	int		i;

	dirs = ft_split(path_val, ':');
	i = 0;
	while (dirs && dirs[i])
	{
		result = try_path(dirs[i], cmd);
		if (result)
			return (free_array(dirs), result);
		i++;
	}
	free_array(dirs);
	return (NULL);
}

char	*resolve_path(char *cmd, t_env *env)
{
	char	*path_val;

	if (!cmd || !*cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, X_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	path_val = env_get(env, "PATH");
	if (!path_val)
		return (NULL);
	return (search_in_path(cmd, path_val));
}
