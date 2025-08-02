/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/29 12:44:55 by ldarsa            #+#    #+#             */
/*   Updated: 2024/08/29 14:15:01 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

// char *returnvar(char *str, t_env *head)
// {
// 		size_t len;
// 		int i;

// 		str = ft_strjoin(str, "=");
// 		len = ft_strlen(str);
// 		while (head)
// 		{
// 			i = 0;
// 			if (ft_strncmp(str, head->string, len) == 0)
// 			{
// 				while (head->string[i] != '=')
// 					i++;
// 				return (ft_strdup(&head->string[i + 1]));
// 			}
// 			head = head->next;
// 		}
// 		return (ft_strdup(""));
// }


// char	*expand(char *str, t_env *env)
// {
// 	int		i;
// 	int		j;
// 	char	*result;
// 	char	*sub;
// 	char	*new;

// 	i = 0;
// 	new = ft_strdup("");
// 	while (str[i])
// 	{
// 		j = i;
// 		if (str[i] == '$')
// 		{
// 			while (str[j] && str[j + 1] != '\'' && str[j + 1] != '$' && str[j + 1] != '+' && str[j + 1] != ' ')
// 				j++;
// 			sub = ft_substr(str, i + 1, j - i);
// 			// sub=ft_strjoin(sub,"=");
// 			ft_printf("in quotes expand $: %s \n",sub);
// 			result = returnvar(sub, env);
// 			free(sub);
// 			sub = NULL;
// 			i = j + 1;
// 		}
// 		else
// 		{
			
// 			while (str[j] && str[j + 1] != '$')
// 				j++;
// 			result = ft_substr(str, i, j - i + 1);
// 			ft_printf("in quotes expand else: %s \n",result);
// 			i = j + 1;
// 		}
// 		new = ft_strjoin(new, result);
// 		free(result);
// 		result = NULL;
// 	}
// 	return (new);
// }

// void	quotes(t_node *head, t_env *env)
// {
// 	int		i;
// 	int		j;
// 	char	*str;
// 	char	*sub;
// 	char	*result;
// 	char	*new;

// 	while (head)
// 	{
// 		new = ft_strdup("");
// 		i = 0;
// 		str = head->string;
// 		while (str[i])
// 		{
// 			if (str[i] == '\"')
// 			{
// 				i++;
// 				j = i;
// 				if (str[j] == '\"')
// 				{
// 					i++;
// 					continue ;
// 				}
// 				while (str[j] && str[j + 1] != '\"')
// 					j++;
// 				sub = ft_substr(str, i, j - i + 1);
// 				ft_printf("in quotes handling ||| sub: %s \n",sub);
// 				result = expand(sub, env);
// 				free(sub);
// 				sub = NULL;
// 				i = j + 2;
// 				ft_printf("in quotes handling ^^^ \": %s \n",result);
// 			}
// 			else if (str[i] == '\'')
// 			{
// 				i++;
// 				j = i;
// 				if (str[j] == '\'')
// 				{
// 					i++;
// 					continue ;
// 				}
// 				while (str[j] && str[j + 1] != '\'')
// 					j++;
// 				result = ft_substr(str, i, j - i + 1);
// 				i = j + 2;
// 				ft_printf("in quotes handling \': %s \n",result);
// 			}
// 			else
// 			{
// 				j = i;
// 				while (str[j] && str[j + 1] != '\'' && str[j + 1] != '\"')
// 					j++;
// 				sub = ft_substr(str, i, j - i + 1);
// 				ft_printf("in quotes handling else sub : %s \n",sub);
// 				result = expand(sub, env);
// 				free(sub);
// 				sub = NULL;
// 				i = j + 1;
// 				ft_printf("in quotes handling else: %s \n",result);
// 			}
// 			new = ft_strjoin(new, result);
// 			free(result);
// 			result = NULL;
// 		}
// 		free(head->string);
// 		head->string = new;
// 		head = head->next;
// 		ft_printf("new : %s \n",new);
// 	}
	
// }
char *returnvar(char *str, t_env *head)
{
    size_t len;
    int i;
    char *result = NULL;
    char *str_with_equals;

    str_with_equals = ft_strjoin(str, "=");  // Concatenate '=' safely
    len = ft_strlen(str_with_equals);
    
    while (head)
    {
        if (ft_strncmp(str_with_equals, head->string, len) == 0)
        {
            i = len - 1;  // Start after the '='
            result = ft_strdup(&head->string[i + 1]);
            break;
        }
        head = head->next;
    }
    free(str_with_equals);  // Free the joined string to prevent leaks
    return (result ? result : ft_strdup(""));
}

char *expand(char *str, t_env *env)
{
    int i = 0, j;
    char *result;
    char *sub;
    char *new = ft_strdup("");  // Allocate initially to avoid uninitialized memory issues
    char *temp;

    while (str[i])
    {
        j = i;
        if (str[i] == '$')
        {
            j++;  // Move past '$'
            while (str[j] && str[j] != '\'' && str[j] != '$' && str[j] != '+' && str[j] != ' ')
                j++;
            sub = ft_substr(str, i + 1, j - i - 1);  // Extract variable name (without '$')
            result = returnvar(sub, env);
            free(sub);
            i = j;  // Move i to the end of the variable
        }
        else
        {
            while (str[j] && str[j] != '$')
                j++;
            result = ft_substr(str, i, j - i);  // Extract non-variable text
            i = j;
        }

        temp = new;
        new = ft_strjoin(new, result);
        free(temp);
        free(result);
    }
    return (new);
}

void quotes(t_node *head, t_env *env)
{
    int i, j;
    char *str;
    char *sub;
    char *result;
    char *new;
    char *temp;

    while (head)
    {
        new = ft_strdup("");  // Start with an empty string
        i = 0;
        str = head->string;
        
        while (str[i])
        {
            if (str[i] == '\"')
            {
                i++;
                j = i;
                while (str[j] && str[j] != '\"')
                    j++;
                sub = ft_substr(str, i, j - i);  // Extract content within quotes
                result = expand(sub, env);
                free(sub);
                i = j + 1;  // Move past the closing quote
            }
            else if (str[i] == '\'')
            {
                i++;
                j = i;
                while (str[j] && str[j] != '\'')
                    j++;
                result = ft_substr(str, i, j - i);  // Extract content within single quotes
                i = j + 1;  // Move past the closing quote
            }
            else
            {
                j = i;
                while (str[j] && str[j] != '\'' && str[j] != '\"')
                    j++;
                sub = ft_substr(str, i, j - i);  // Extract content outside of quotes
                result = expand(sub, env);
                free(sub);
                i = j;
            }

            temp = new;
            new = ft_strjoin(new, result);
            free(temp);
            free(result);
        }
        
        free(head->string);
        head->string = ft_strdup(new);  // Replace old string with the new one
        free(new);  // Free the temporary new string
        head = head->next;
    }
}

// char *returnvar(char *str, t_env *head)
// {
//     size_t len;
//     int i;
//     char *result = NULL;

//     str = ft_strjoin(str, "=");
//     len = ft_strlen(str);
//     while (head)
//     {
//         i = 0;
//         if (ft_strncmp(str, head->string, len) == 0)
//         {
//             while (head->string[i] != '=')
//                 i++;
//             result = ft_strdup(&head->string[i + 1]);
//             break;
//         }
//         head = head->next;
//     }
//     free(str);  // Free the joined string to prevent leaks
//     return (result ? result : ft_strdup(""));
// }

// char *expand(char *str, t_env *env)
// {
//     int i, j;
//     char *result;
//     char *sub;
//     char *new = ft_strdup("");  // Allocate initially to avoid uninitialized memory issues
//     char *temp;

//     i = 0;
//     while (str[i])
//     {
//         j = i;
//         if (str[i] == '$')
//         {
//             while (str[j] && str[j + 1] != '\'' && str[j + 1] != '$' && str[j + 1] != '+' && str[j + 1] != ' ')
//                 j++;
//             sub = ft_substr(str, i + 1, j - i);
//             result = returnvar(sub, env);
//             free(sub);
//             i = j + 1;
//         }
//         else
//         {
//             while (str[j] && str[j + 1] != '$')
//                 j++;
//             result = ft_substr(str, i, j - i + 1);
//             i = j + 1;
//         }

//         temp = new;
//         new = ft_strjoin(new, result);
//         free(temp);
//         free(result);
//     }
//     return (new);
// }

// void quotes(t_node *head, t_env *env)
// {
//     int i, j;
//     char *str;
//     char *sub;
//     char *result;
//     char *new;
//     char *temp;

//     while (head)
//     {
//         new = ft_strdup("");  // Start with an empty string
//         i = 0;
//         str = head->string;
//         while (str[i])
//         {
//             if (str[i] == '\"')
//             {
//                 i++;
//                 j = i;
//                 if (str[j] == '\"')
//                 {
//                     i++;
//                     continue;
//                 }
//                 while (str[j] && str[j + 1] != '\"')
//                     j++;
//                 sub = ft_substr(str, i, j - i + 1);
//                 result = expand(sub, env);
//                 free(sub);
//                 i = j + 2;
//             }
//             else if (str[i] == '\'')
//             {
//                 i++;
//                 j = i;
//                 if (str[j] == '\'')
//                 {
//                     i++;
//                     continue;
//                 }
//                 while (str[j] && str[j + 1] != '\'')
//                     j++;
//                 result = ft_substr(str, i, j - i + 1);
//                 i = j + 2;
//             }
//             else
//             {
//                 j = i;
//                 while (str[j] && str[j + 1] != '\'' && str[j + 1] != '\"')
//                     j++;
//                 sub = ft_substr(str, i, j - i + 1);
//                 result = expand(sub, env);
//                 free(sub);
//                 i = j + 1;
//             }

//             temp = new;
//             new = ft_strjoin(new, result);
//             free(temp);
//             free(result);
//         }
//         free(head->string);
//         head->string = ft_strdup(new);
// 		free(new);
//         head = head->next;
//     }
// }
