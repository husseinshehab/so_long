#include "../includes/minishell.h"

char	*get_env_path(const char *location, t_minishell *mini, int size)
{
	t_env	*ptr;
	char	*path;

	ptr = mini->env;
	path = NULL;
	while (ptr)
	{
		if (strncmp(location, ptr->string, size) == 0)
		{
			path = ft_substr(ptr->string, size, strlen(ptr->string) - size);
		}
		ptr = ptr->next;
	}
	return (path);
}

int	update_old_pwd(t_minishell *mini, const char *currentpwd)
{
	t_env	*ptr;

	ptr = mini->env;
	while (ptr)
	{
		if (strncmp("OLDPWD=", ptr->string, 7) == 0)
		{
			free(ptr->string);
			ptr->string = ft_strjoin("OLDPWD=", currentpwd);
			return (1);
		}
		ptr = ptr->next;
	}
	printf("error updating old pwd\n");
	return (0);
}

int	update_pwd(t_minishell *mini, const char *currentpwd)
{
	t_env	*ptr;

	ptr = mini->env;
	while (ptr)
	{
		if (strncmp("PWD=", ptr->string, 4) == 0)
		{
			free(ptr->string);
			ptr->string = ft_strjoin("PWD=", currentpwd);
			return (1);
		}
		ptr = ptr->next;
	}
	printf("error updating pwd\n");
	return (0);
}

int	go_to_home(t_minishell *mini)
{
	char	*home_path;
	char	currentpwd[BUFFER_SIZE];

	if (!getcwd(currentpwd, BUFFER_SIZE))
		return (0);
	if (!update_old_pwd(mini, currentpwd))
		return (0);
	home_path = get_env_path("HOME=", mini, 5);
	if (home_path == NULL)
	{
		printf("cd: HOME not set!\n");
		return (0);
	}
	if (chdir(home_path) == -1)
	{
		perror("cd");
		free(home_path);
		return (0);
	}
	if (!getcwd(currentpwd, BUFFER_SIZE))
		return (0);
	update_pwd(mini, currentpwd);
	free(home_path);
	return (1);
}

int	go_back(t_minishell *mini)
{
	char	currentpwd[BUFFER_SIZE];

	if (!getcwd(currentpwd, BUFFER_SIZE))
		return (0);
	if (!update_old_pwd(mini, currentpwd))
		return (0);
	if (chdir("..") == -1)
	{
		perror("cd");
		return (0);
	}
	if (!getcwd(currentpwd, BUFFER_SIZE))
		return (0);
	update_pwd(mini, currentpwd);
	return (1);
}
