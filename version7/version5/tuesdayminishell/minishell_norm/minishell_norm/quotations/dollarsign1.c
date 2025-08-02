/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollarsign1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/28 17:18:30 by ldarsa            #+#    #+#             */
/*   Updated: 2024/08/29 11:32:00 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*returnvar(char *str, t_env *head)
{
	size_t	len;
	int		i;

	len = ft_strlen(str);
	while (head)
	{
		i = 0;
		if (ft_strncmp(str, head->string, len) == 0)
		{
			while (head->string[i] != '=')
				i++;
			return (ft_strdup(&head->string[i + 1]));
		}
		head = head->next;
	}
	return (NULL);
}

// void	expand(t_strlist *head, t_strlist *first, t_strlist *second, t_env *env)
// {
// 	t_strlist	*dollar;
// 	t_strlist	*parent;
// 	t_strlist	*temp;
// 	t_strlist	*ptr;
// 	char		*varchar;
// 	char		*expanded;
// 	int			i;

// 	if (!head || !second || !first || !env)
// 		return ;
// 	dollar = first->next;
// 	parent = first;
// 	while (dollar && dollar->next != second)
// 	{
// 		ptr = NULL;
// 		if (dollar->c == '$')
// 		{
// 			dollar = parent;
// 			temp = dollar->next;
// 			remove_char_node(&head, temp);
// 			temp = dollar->next;
// 			while (temp && temp->c != '$' && temp->c != ' ' && temp->c != '\"' && temp->c != '\'')
// 			{
// 				add_char_node(&ptr, temp->c);
// 				remove_char_node(&head, temp);
// 				temp = dollar->next;
// 			}
// 			varchar = lltostr(ptr);
// 			expanded = returnvar(varchar, env);
// 			free(varchar);
// 			i = 0;
// 			while (expanded[i])
// 			{
// 				dollar->next = create_char_node(expanded[i]);
// 				dollar = dollar->next;
// 				if (!expanded[i + 1])
// 				{
// 					dollar->next = temp;
// 				}
// 				i++;
// 			}
// 			parent = dollar;
// 			dollar = dollar->next;
// 		}
// 		else
// 		{
// 			parent = dollar;
// 			dollar = dollar->next;
// 		}
// 	}
// }



// void	quotations(t_node *head, t_env *env)
// {
// 	t_strlist	*ptr;
// 	t_strlist	*first;
// 	t_strlist	*second;

// 	ptr = NULL;
// 	while (head)
// 	{
// 		ptr = str_to_ll(head->string);
// 		first = ptr;
// 		while (first)
// 		{
// 			if (first->c == '\"')
// 			{
// 				second = first->next;
// 				while (second && second->c != '\"')
// 					second = second->next;
// 				ft_printf("%c\t%c\n", first->c, second->c);
// 				if (second)
// 					expand(ptr, first, second, env);
// 				first = second->next;
// 			}
// 			else if (first->c == '\'')
// 			{
// 				while (first && first->c != '\'')
// 					first = first->next;
// 				first = second->next;
// 			}
// 			else
// 			{
// 				second = first->next;
// 				while (second->next && second->c != '\"' && second->c != '\'')
// 					second = second->next;
// 				ft_printf("%c\t%c\n", first->c, second->c);
// 				if (second)
// 					expand(ptr, first, second, env);
// 				first = second->next;
// 			}
// 		}
// 		free(head->string);
// 		head->string = lltostr(ptr);
// 		ft_printf("%s\n", head->string);
// 		head = head->next;
// 	}
// }

void	expand(t_strlist *head, t_strlist *first, t_strlist *second, t_env *env)
{
	t_strlist	*dollar;
	t_strlist	*temp;
	t_strlist	*ptr;
	char		*varchar;
	char		*expanded;
	int			i;

	if (!head || !first || !second || !env)
		return ;
	dollar = first;
	while (dollar && dollar != second)
	{
		ptr = NULL;
		if (dollar->c == '$')
		{
			temp = dollar->next;
			while (temp && temp->c != '$' && temp->c != ' ')
			{
				ft_printf("%c\t", temp->c);
				add_char_node(&ptr, temp->c);
				remove_char_node(&head, temp);
				temp = dollar->next;
				if (temp == second)
				{
					break ;
				}
			}
			ft_printf("%c", temp->c);
			ft_printf("\n");
			varchar = lltostr(ptr);
			expanded = returnvar(varchar, env);
			ft_printf("%s\t%s\n", varchar, expanded);
			free(varchar);
			i = 0;
			while (expanded[i])
			{
				dollar->next = create_char_node(expanded[i]);
				dollar = dollar->next;
				if (!expanded[i + 1])
				{
					dollar->next = temp;
				}
				i++;
			}
			dollar = dollar->next;
		}
		else
			dollar = dollar->next;
	}
}

void	quotations(t_node *head, t_env *env)
{
	t_strlist	*ptr;
	t_strlist	*first;
	t_strlist	*second;

	ptr = NULL;
	while (head)
	{
		ptr = str_to_ll(head->string);
		first = ptr;
		while (first)
		{
			if (first->c == '\"')
			{
				first = first->next;
				if (first->c == '\"')
				{
					first = first->next;
					continue ;
				}
				second = first;
				while (second && second->next && second->next->c != '\"')
					second = second->next;
				if (second)
					expand(ptr, first, second, env);
				first = second->next->next;
			}
			else if (first->c == '\'')
			{
				first = first->next;
				while (first && first->c != '\'')
					first = first->next;
				first = first->next;
			}
			else
			{
				second = first;
				while (second->next && second->next->c != '\''
					&& second->next->c != '\"')
				{
					second = second->next;
				}
				expand(ptr, first, second, env);
				first = second->next;
			}
		}
		free(head->string);
		head->string = lltostr(ptr);
		ft_printf("%s\n", head->string);
		head = head->next;
	}
}
