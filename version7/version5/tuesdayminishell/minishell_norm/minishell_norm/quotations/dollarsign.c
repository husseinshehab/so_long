/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollarsign.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/27 13:27:15 by hshehab           #+#    #+#             */
/*   Updated: 2024/08/29 14:08:20 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

// int	is_present(char *str)


// void	expand(t_node *ptr, int i, int j, t_env *env)
// {
// }

// void	dealing_with_quot(t_node *head, t_env *env)
// {
// 	int	i;
// 	int	j;

// 	while (head)
// 	{
// 		i = 0;
// 		while (head->string[i])
// 		{
// 			if (head->string[i] == '\"')
// 			{
// 				j = i;
// 				while (head->string[j] && head->string[j] != '\"')
// 					j++;
// 				if (head->string[j] == '\"')
// 				{
// 					expand(head, i, j, env);
// 					i = j + 1;
// 				}
// 				// else
// 				// 	here_doc();
// 			}
// 			else if (head->string[i] == '\'')
// 			{
// 				while (head->string[i] && head->string[i] != '\'')
// 					i++;
// 				if (head->string[j] == '\'')
// 					i++;
// 				// else
// 				// 	here_doc();
// 			}
// 			else
// 			{
// 				j = i;
// 				while (head->string[j] && head->string[j] != '\''
// 					&& head->string[j] != '\"')
// 					j++;
// 				expand(head, i, j, env);
// 			}
// 		}
// 	}
// }




//CHARGPT
// void dealing_with_quot(t_node *head, t_env *env)
// {
//     t_strlist *ptr;
//     t_strlist *first;
//     t_strlist *second;

//     while (head)
//     {
//         ptr = str_to_ll(head->string);
//         first = ptr;

//         while (first)
//         {
//             if (first->c == '\"')
//             {
//                 second = first->next;
//                 while (second && second->c != '\"')
//                     second = second->next;
                
//                 if (second && second->c == '\"')
//                 {
//                     expand(head, first, second, env);
//                     first = second->next;
//                 }
//                 else
//                 {
//                     first = NULL; // No closing quote found
//                 }
//             }
//             else if (first->c == '\'')
//             {
//                 while (first && first->c != '\'')
//                     first = first->next;
                
//                 if (first && first->c == '\'')
//                     first = first->next;
//             }
//             else
//             {
//                 second = first;
//                 while (second->next && second->next->c != '\'' && second->next->c != '\"')
//                     second = second->next;
                
//                 expand(head, first, second, env);
//                 first = second->next;
//             }
//         }
        
//         free_strlist(ptr);
//         ptr = NULL;
//         head = head->next; // Move to the next node in the list
//     }
// }

// char    *returnvar(char *str, t_env *head)
// {
// 	size_t	len;
// 	int		i;

// 	len = ft_strlen(str);
// 	while (head)
// 	{
// 		i = 0;
// 		if (ft_strncmp(str, head->string, len))
// 		{
// 			while (head->string[i] != '=')
// 				i++;
// 			return (ft_strdup(&head->string[i]));
// 		}
// 		head = head->next;
// 	}
// 	return (NULL);
// }



// void	expand(t_strlist *head, t_strlist *first, t_strlist *second, t_env *env)
// {
// 	t_strlist	*temp;
// 	t_strlist	*dollar;
// 	t_strlist	*varlist;
// 	char		*varchar;
// 	char		*expanded;
// 	int         i;

// 	temp = first;
// 	varlist = NULL;
// 	while (temp && temp != second)
// 	{
// 		if (temp->next->c == '$')
// 		{
// 			dollar = temp->next;
// 			while (dollar->c != ' ')
// 			{		if (dollar->c != '$')
// 						add_char_node(&varlist, dollar->c);
// 					remove_char_node(&head, dollar);
// 					dollar = temp->next;
// 			}
// 			add_char_node(&varlist, '=');
// 			varchar = lltostr(varlist);
// 			expanded = returnvar(varchar, env);
//             ft_printf("%s\t%s\n", varchar, expanded);
// 			if(expanded)
// 			{
// 				i = 0;
// 				while(expanded[i])
// 				{
// 					temp->next = create_char_node(expanded[i]);
// 					temp->next->next = dollar;
// 				}
// 			}
// 			free(expanded);
// 			free(varchar);
// 			free_strlist(varlist);
// 		}
// 		temp = temp->next;
// 	}
// }

// void	dealing_with_quot(t_node *head, t_env *env)
// {
// 	t_strlist	*ptr;
// 	t_strlist	*first;
// 	t_strlist	*second;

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
// 				if (second->c == '\"')
// 					expand(ptr, first, second, env);
// 				first = second->next;
// 			}
// 			else if (first->c == '\'')
// 			{
// 				while (first && first->c != '\'')
// 					first = first->next;
// 				if (first->c == '\'')
// 					first = first->next;
// 			}
// 			else
// 			{
// 				second = first;
// 				while (second->next && second->next->c != '\''
// 					&& second->next->c != '\"')
// 					second = second->next;
// 				expand(ptr, first, second, env);
// 				first = second->next;
// 			}
// 		}
//         head->string = lltostr(ptr);
// 		free_strlist(ptr);
// 		ptr = NULL;
//         head = head->next;
// 	}
// }

////////////katabne ekher shi
// char *returnvar(char *str, t_env *head)
// {
//     size_t len;
//     int i;

//     len = ft_strlen(str);
//     while (head)
//     {
//         i = 0;
//         if (ft_strncmp(str, head->string, len) == 0)
//         {
//             while (head->string[i] != '=')
//                 i++;
//             return (ft_strdup(&head->string[i + 1])); // Skip '=' to get the value
//         }
//         head = head->next;
//     }
//     return NULL;
// }
// void expand(t_strlist *first, t_strlist *second, t_env *env)
// {
//     t_strlist *temp;
//     t_strlist *dollar;
//     t_strlist *varlist;
//     char *varchar;
//     char *expanded;
//     int i;

//     temp = first;
//     varlist = NULL;

//     while (temp && temp != second)
//     {
//         if (temp->c == '$')
//         {
//             dollar = temp->next;
//             while (dollar && dollar->c != ' ' && dollar->c != '\"' && dollar->c != '\'')
//             {
//                 if (dollar->c != '$')
//                     add_char_node(&varlist, dollar->c);
//                 dollar = dollar->next;
//             }

//             add_char_node(&varlist, '\0'); // Null-terminate for string conversion
//             varchar = lltostr(varlist);
//             expanded = returnvar(varchar, env);

//             if (expanded)
//             {
//                 i = 0;
//                 while (expanded[i])
//                 {
//                     temp->next = create_char_node(expanded[i]);
//                     temp = temp->next;
//                     i++;
//                 }
//                 temp->next = dollar; // Link the rest of the list
//             }

//             free(expanded);
//             free(varchar);
//             free_strlist(varlist);
//         }
//         else
//         {
//             temp = temp->next;
//         }
//     }
// }
// void dealing_with_quot(t_node *head, t_env *env)
// {
//     t_strlist *ptr;
//     t_strlist *first;
//     t_strlist *second;

//     while (head)
//     {
//         ptr = str_to_ll(head->string);
//         first = ptr;

//         while (first)
//         {
//             if (first->c == '\"')
//             {
//                 second = first->next;
//                 while (second && second->c != '\"')
//                     second = second->next;

//                 if (second && second->c == '\"')
//                     expand(first, second, env);

//                 first = second ? second->next : NULL; // Proceed to the next segment
//             }
//             else if (first->c == '\'')
//             {
//                 while (first && first->c != '\'')
//                     first = first->next;

//                 if (first && first->c == '\'')
//                     first = first->next;
//             }
//             else
//             {
//                 second = first;
//                 while (second->next && second->next->c != '\'' && second->next->c != '\"')
//                     second = second->next;

//                 expand(first, second, env);
//                 first = second->next;
//             }
//         }
//         free_strlist(ptr);
//         head = head->next; // Move to the next node
//     }
// }
///////////////////////////////////////////////////////////////////////////////////////////////////////////

char *returnvar(char *str, t_env *head)
{
    size_t len;
    int i;

    len = ft_strlen(str);
    while (head)
    {
        i = 0;
        if (ft_strncmp(str, head->string, len) == 0)
        {
            while (head->string[i] != '=')
                i++;
            return (ft_strdup(&head->string[i + 1])); // Skip '=' to get the value
        }
        head = head->next;
    }
    return NULL;
}

// void expand(t_strlist *first, t_strlist *second, t_env *env)
// {
//     t_strlist *temp;
//     t_strlist *dollar;
//     t_strlist *varlist;
//     char *varchar;
//     char *expanded;

//     temp = first;
//     varlist = NULL;

//     while (temp && temp != second)
//     {
//         if (temp->c == '$')
//         {
//             dollar = temp->next;
//             while (dollar && dollar->c != ' ' && dollar->c != '\"' && dollar->c != '\'' && dollar->c != '\0')
//             {
//                 if (dollar->c != '$')
//                     add_char_node(&varlist, dollar->c);
//                 dollar = dollar->next;
//             }
//             add_char_node(&varlist, '\0'); // Null-terminate for string conversion
//             varchar = lltostr(varlist);
//             expanded = returnvar(varchar, env);

//             if (expanded)
//             {
//                 temp->next = NULL; // Disconnect the rest of the list temporarily
//                 t_strlist *last = temp;
//                 while (*expanded)
//                 {
//                     last->next = create_char_node(*expanded++);
//                     last = last->next;
//                 }
//                 last->next = dollar; // Reconnect the remainder of the list
//             }

//             free(expanded);
//             free(varchar);
//             free_strlist(varlist);

//             // Move temp to the end of the newly added nodes
//             while (temp->next)
//                 temp = temp->next;
//         }
//         else
//         {
//             temp = temp->next;
//         }
//     }
// }


// void dealing_with_quot(t_node *head, t_env *env)
// {
//     t_strlist *ptr;
//     t_strlist *first;
//     t_strlist *second;

//     while (head)
//     {
//         ptr = str_to_ll(head->string);
//         first = ptr;

//         while (first)
//         {
//             if (first->c == '\"')
//             {
//                 second = first->next;
//                 while (second && second->c != '\"')
//                     second = second->next;

//                 if (second && second->c == '\"')
//                     expand(first->next, second, env); // Process within quotes

//                 first = second ? second->next : NULL; // Move past the closing quote
//             }
//             else if (first->c == '\'')
//             {
//                 while (first && first->c != '\'')
//                     first = first->next;

//                 if (first && first->c == '\'')
//                     first = first->next;
//             }
//             else
//             {
//                 second = first;
//                 while (second->next && second->next->c != '\'' && second->next->c != '\"')
//                     second = second->next;

//                 expand(first, second, env); // Process unquoted text
//                 first = second ? second->next : NULL; // Move to the next segment
//             }
//         }
//         free_strlist(ptr);
//         head = head->next; // Move to the next node
//     }
// }

