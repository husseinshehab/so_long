/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/27 18:18:04 by hshehab           #+#    #+#             */
/*   Updated: 2024/07/30 12:47:15 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	go_to_last(t_minishell *mini)
{
	char	*last_path;
	char	currentpwd[BUFFER_SIZE];

	if (!getcwd(currentpwd, BUFFER_SIZE))
		return (0);
	last_path = get_env_path("OLDPWD=", mini, 7);
	if (last_path == NULL)
		return (printf("cd: OLDPWD not set!\n"), 0);
	if (chdir(last_path) == -1)
		return (perror("cd"), free(last_path), 0);
	if (!update_old_pwd(mini, currentpwd))
	{
		free(last_path);
		return (0);
	}
	if (!update_pwd(mini, currentpwd))
	{
		free(last_path);
		return (0);
	}
	free(last_path);
	return (1);
}

int	ft_cd(char **path, t_minishell *mini)
{
	struct stat	statbuf;
	char		cwd[BUFFER_SIZE];

	if (ft_strncmp(path[1], "..", 3) == 0)
		return go_back(mini);
	else if (ft_strncmp(path[1], "", 1) == 0 || ft_strncmp(path[1], "~",
			2) == 0)
		return go_to_home(mini);
	else if (ft_strncmp(path[1], "-", 2) == 0)
		return go_to_last(mini);
	if (stat(path[1], &statbuf) == -1)
		return (printf("cd: no such file or directory: %s\n", path[1]), 0);
	if (!S_ISDIR(statbuf.st_mode))
		return (printf("cd: not a directory: %s\n", path[1]), 0);
	if (chdir(path[1]) == -1)
		return (perror("cd"), 0);
	if (!getcwd(cwd, BUFFER_SIZE))
		return (0);
	if (!update_old_pwd(mini, cwd))
		return (0);
	if (!update_pwd(mini, cwd))
		return (0);
	return (1);
}
