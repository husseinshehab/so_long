/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/27 14:26:53 by hshehab           #+#    #+#             */
/*   Updated: 2024/07/30 12:47:23 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	no_new_line(char *s)
{
	int	i;

	if (s[0] != '-')
		return (0);
	i = 1;
	while (s[i] != '\0')
	{
		if (s[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

void	print_echo_arg(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '\\' && (str[i + 1] == '\\' || str[i + 1] == '\'' || str[i
				+ 1] == '\"'))
		{
			ft_printf("%c", str[i + 1]);
			i++;
		}
		else if (str[i] != '\0')
		{
			ft_printf("%c", str[i]);
		}
		i++;
	}
}

int	ft_echo(char **command)
{
	int	i;
	int	newline;

	i = 1;
	newline = 1;
	if (command[1] && no_new_line(command[1]))
	{
		newline = 0;
		i++;
	}
	while (command[i])
	{
		print_echo_arg(command[i]);
		i++;
		if (command[i])
			ft_printf(" ");
	}
	if (newline)
		ft_printf("\n");
	return (1);
}
