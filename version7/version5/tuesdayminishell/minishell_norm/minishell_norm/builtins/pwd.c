#include "../includes/minishell.h"

int	ft_pwd(void)
{
	char	cwd[BUFFER_SIZE];

	if (getcwd(cwd, BUFFER_SIZE))
	{
		printf("%s\n", cwd);
		return (1);
	}
	return (0);
}
