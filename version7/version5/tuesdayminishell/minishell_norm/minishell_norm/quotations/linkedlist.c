/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linkedlist.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 15:08:56 by hshehab           #+#    #+#             */
/*   Updated: 2024/08/28 18:21:32 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

t_strlist	*create_char_node(char x)
{
	t_strlist	*ptr;

	ptr = (t_strlist *)malloc(sizeof(t_strlist));
	if (!ptr)
		return (NULL);
	ptr->c = x;
	ptr->next = NULL;
	return (ptr);
}

int	add_char_node(t_strlist **head, char x)
{
	t_strlist	*new_node;
	t_strlist	*last;

	if (!head)
		return (0);
	new_node = create_char_node(x);
	if (!new_node)
		return (0);
	if (!*head)
	{
		*head = new_node;
		return (1);
	}
	last = *head;
	while (last->next)
	{
		last = last->next;
	}
	last->next = new_node;
	return (1);
}

int	remove_char_node(t_strlist **head, t_strlist *remove)
{
	t_strlist	*temp;

	if (!(*head) || !remove || !head)
		return (0);
	if (*head == remove)
	{
		*head = (*head)->next;
		remove->next = NULL;
		return (free(remove), 1);
	}
	temp = *head;
	while (temp)
	{
		if (temp->next == remove)
		{
			temp->next = remove->next;
			remove->next = NULL;
			free(remove);
			break ;
		}
		temp = temp->next;
	}
	if (!temp)
		return (0);
	return (1);
}

char	*lltostr(t_strlist *head)
{
	int			count;
	char		*str;
	int			i;
	t_strlist	*temp;

	if (!head)
		return (NULL);
	count = 0;
	i = 0;
	temp = head;
	while (head)
	{
		head = head->next;
		count++;
	}
	str = (char *)malloc(sizeof(char) * (count + 1));
	if (!str)
		return (NULL);
	while (temp)
	{
		str[i++] = temp->c;
		temp = temp->next;
	}
	str[i] = '\0';
	return (str);
}

t_strlist	*str_to_ll(char *str)
{
	t_strlist	*ptr;
	int			i;

	if (!str)
		return (NULL);
	ptr = NULL;
	i = 0;
	while (str[i])
	{
		add_char_node(&ptr, str[i]);
		i++;
	}
	return (ptr);
}

void	print_charll(t_strlist *head)
{
	while (head)
	{
		ft_printf("%c",head->c);
		head = head->next;
	}
}
