/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/30 13:20:31 by hshehab           #+#    #+#             */
/*   Updated: 2024/08/27 16:55:08 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

char	*process_nextpart(char *str, char *header)
{
    char    **nextpart;
    char    *temp;
    size_t  len;

    nextpart = ft_split1(str, '=');
    if (!nextpart)
        return (perror("ft_split1"), NULL);
    char *joined = NULL;
    if (nextpart[1] && nextpart[1][0] == '\"' && nextpart[1][ft_strlen1(nextpart[1]) - 1] == '\"')
    {
        len = ft_strlen1(nextpart[1]) - 2;
        temp = malloc(len + 1);
        if (!temp)
            return (perror("malloc"), free_char_matrix(nextpart), NULL);
        strncpy(temp, nextpart[1] + 1, len);
        temp[len] = '\0';
        joined = ft_strjoin(header, temp);
        free(temp);
    }
    else if (nextpart[1])
        joined = ft_strjoin(header, nextpart[1]);
    else
        joined = ft_strdup(header);
    return (free_char_matrix(nextpart), joined);
}

void update_or_add_env(t_env *env,  char *str, char *header)
{
    t_env   *ptr;

    ptr = env;
    while (ptr)
    {
        if (strncmp(ptr->string, header, ft_strlen1(header)) == 0)
        {
            char *joined = process_nextpart((char *)str, header);
            if (!joined)
            {
                free(header);
                return;
            }
            free(ptr->string);
            ptr->string = joined;
            free(header);
            return ;
        }
        ptr = ptr->next;
    }
    pushtoback_env(env, str);
    free(header);
}

void update_env(char *str, t_env *env)
{
    size_t  index;
    char    *header;

    index = find_equal_sign_index(str);
    header = create_header(str, index);
    if (!header) 
        return ;
    update_or_add_env(env, str, header);
}

void    ft_exort_helper(char **command, t_minishell *mini, int i)
{
    if (foundenv(command[i], mini->env))
        update_env(command[i], mini->env);
    else
        pushtoback_env(mini->env, command[i]);
}

int ft_export(char **command, t_minishell *mini)
{
    int     i;
    t_env   *new;

    new = duplicate_env_list(mini);
    if (!command[1])
        return (bubble_sort_list(new), freelinkedlist_ev(new), 1);
    i = 1;
    while (command[i])
    {
        if (ft_strchr(command[i], '='))
            ft_exort_helper(command, mini, i);
        else
        {
            if (!is_valid_env_name(command[i]))
                return (ft_printf("export: `%s': not a valid identifier\n", command[i]), 1);
            if (!foundenv(command[i], mini->env))
                pushtoback_env(mini->env, command[i]);
        }
        i++;
    }
    return (freelinkedlist_ev(new), 1);
}
