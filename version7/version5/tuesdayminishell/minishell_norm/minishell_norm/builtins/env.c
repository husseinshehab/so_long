/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/02 22:03:37 by hshehab           #+#    #+#             */
/*   Updated: 2024/08/03 11:03:15 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int ft_env(t_minishell *mini)
{
    t_env   *ptr;

    ptr = mini->env;
    while (ptr)
    {
        if (ft_strchr(ptr->string, '='))
        {
            ft_printf("%s\n", ptr->string);
        }
        ptr = ptr->next;
    }
    return (1);
}
