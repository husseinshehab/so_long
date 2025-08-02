/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linkedlist1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 15:40:38 by hshehab           #+#    #+#             */
/*   Updated: 2024/08/27 15:44:13 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	freee(void *ptr)
{
	if (ptr)
	{
		free(ptr);
		ptr = NULL;
	}
}

void	free_strlist(t_strlist *head)
{
	t_strlist	*parent;

	parent = head;
	while (head)
	{
		head = head->next;
		freee(parent);
		parent = head;
	}
	parent = NULL;
	head = NULL;
}
