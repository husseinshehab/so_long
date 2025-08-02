/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/25 18:58:49 by hshehab           #+#    #+#             */
/*   Updated: 2024/08/31 17:42:21 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

t_minishell	*init_minishell(void)
{
	t_minishell	*mini;

	mini = malloc(sizeof(t_minishell));
	mini->env = NULL;
	mini->head = NULL;
	mini->tree = NULL;
	return (mini);
}
void	printlinkedlist_tok(t_node *head)
{
	int	i;

	i = 1;
	if (head == NULL)
	{
		printf("the node is empty");
		return ;
	}
	else
	{
		while (head)
		{
			printf("token node %d: type(%d) string[%s]\n", i, head->type,
				head->string);
			head = head->next;
			i++;
		}
	}
}

void	printlinkedlist_env(t_env *head)
{
	int	i;

	i = 1;
	if (head == NULL)
	{
		printf("the env node is empty");
		return ;
	}
	else
	{
		while (head)
		{
			printf("%s\n", head->string);
			head = head->next;
			i++;
		}
	}
}

void	print_export_string(const char *s)
{
	int	i;
	int	found_equal;

	if (s == NULL)
	{
		return ;
	}
	i = 0;
	found_equal = 0;
	while (s[i] != '\0')
	{
		if (s[i] == '=' && !found_equal)
		{
			printf("%c\"", s[i]);
			found_equal = 1;
		}
		else
		{
			printf("%c", s[i]);
		}
		i++;
	}
	if (found_equal)
		printf("\"\n");
}

void	printlinkedlist_export(t_env *head)
{
	int	i;

	i = 1;
	if (head == NULL)
	{
		printf("the env node is empty");
		return ;
	}
	else
	{
		while (head)
		{
			printf("declare -x ");
			print_export_string(head->string);
			head = head->next;
			i++;
		}
	}
}

void	freelinkedlist_ev(t_env *head)
{
	t_env	*ptr;

	ptr = head;
	while (head)
	{
		head = head->next;
		if (ptr->next != NULL)
		{
			ptr->next = NULL;
		}
		free(ptr->string);
		free(ptr);
		ptr = head;
	}
}
t_env	*createnode_env(char *str)
{
	t_env	*newnode;

	newnode = malloc(sizeof(t_env));
	if (newnode == NULL)
	{
		perror("Failed to allocate memory");
		exit(EXIT_FAILURE);
	}
	newnode->string = ft_strdup(str);
	if (newnode->string == NULL)
	{
		perror("Failed to allocate memory for data");
		exit(EXIT_FAILURE);
	}
	newnode->next = NULL;
	return (newnode);
}

void	freelinkedlist_tok(t_node *head)
{
	t_node	*ptr;

	ptr = head;
	while (head)
	{
		head = head->next;
		if (ptr->previous != NULL)
		{
			ptr->previous = NULL;
		}
		if (ptr->next != NULL)
		{
			ptr->next = NULL;
		}
		free(ptr->string);
		if (ptr != NULL)
			free(ptr);
		ptr = head;
	}
}
t_env	*pushtoback_env(t_env *head, char *str)
{
	t_env	*ptr;
	t_env	*newnode;

	if (head == NULL)
	{
		head = createnode_env(str);
		return (head);
	}
	else
	{
		ptr = head;
		while (ptr->next != NULL)
		{
			ptr = ptr->next;
		}
		newnode = createnode_env(str);
		ptr->next = newnode;
		return (head);
	}
}

t_env	*duplicate_env_list(t_minishell *mini)
{
	t_env	*ptr;
	t_env	*newhead;

	newhead = NULL;
	ptr = mini->env;
	while (ptr)
	{
		newhead = pushtoback_env(newhead, ptr->string);
		ptr = ptr->next;
	}
	return (newhead);
}
t_node	*createnode(char *str, t_type type)
{
	t_node	*newnode;

	newnode = malloc(sizeof(t_node));
	if (newnode == NULL)
	{
		perror("Failed to allocate memory");
		exit(EXIT_FAILURE);
	}
	newnode->string = ft_strdup(str); // Copy the string into the node
	if (newnode->string == NULL)
	{
		perror("Failed to allocate memory for data");
		exit(EXIT_FAILURE);
	}
	newnode->type = type;
	newnode->next = NULL;
	newnode->previous = NULL;
	return (newnode);
}

// Function to add a node to the end of the list
t_node	*pushtoback(t_node *head, char *str, t_type type)
{
	t_node	*ptr;
	t_node	*newnode;

	if (head == NULL)
	{
		return (createnode(str, type));
	}
	else
	{
		ptr = head;
		while (ptr->next != NULL)
		{
			ptr = ptr->next;
		}
		newnode = createnode(str, type);
		newnode->previous = ptr;
		ptr->next = newnode;
		return (head);
	}
}

char	*trim_my_token(char *src, int j, int i)
{
	char	*rstr;
	int		k;

	if (j > i || j < 0 || i < 0) // Adding boundary checks
	{
		rstr = malloc(sizeof(char));
		if (rstr == NULL)
			return (NULL);
		rstr[0] = '\0';
		return (rstr);
	}
	rstr = malloc(sizeof(char) * (i - j + 2));
	if (rstr == NULL)
		return (NULL);
	k = 0;
	while (j <= i)
	{
		rstr[k++] = src[j++];
	}
	rstr[k] = '\0';
	return (rstr);
}
// char	*extract_quotes(char *str, int *i, int j, t_type *type)
// {
// 	char	*rstr;
// 	char *str1;
// 	int k;
// 	k = (*i)+1;
// 	*type = WORD;
// 	ft_printf("%c", str[(*i)]);
// 	(*i)++;
// 	ft_printf("in the double\n");
// 	while (str[k] != '\0' && str[k] != '\"')
// 	{
// 		(k)++;
// 	}
// 	if (str[k] == '\0')
// 	{
// 		printf("UNCLOSED DOUBLE QOUTES!\n");
// 		return (NULL);
// 	}
// 	if (str[(k) + 1] == '\"')
// 	{
// 		(*i) = k;
// 		str1 = extract_quotes(str, i, j, type);
// 		free(str1);
// 	}
// 	else if (str[(k) + 1] == '\'')
// 	{
// 		(*i)=k;
// 		str1=extract_quotes1(str, i, j, type);
// 		free(str1);
// 	}
// 	while (str[k] != '|' && str[k] != '>' && str[k] != '<' && str[k] != ' '
// 		&& str[k] != '\0')
// 	{
// 		(k)++;
// 	}
	
// 	(*i)= k;
// 	rstr = NULL;
// 	rstr = trim_my_token(str, j, ((*i) - 1));
// 	return (rstr);
// }
// char	*extract_quotes1(char *str, int *i, int j, t_type *type)
// {
// 	char	*rstr;
// 	char *str1;
// 	*type = WORD;
// 	int k;
// 	k = (*i)+1;
// 	ft_printf("%c", str[(*i)]);
// 	// if (str[(*i)] == '\'')
// 	// 	(*i)++;
// 	ft_printf("in the single\n");
// 	while (str[k] != '\0' && str[k] != '\'')
// 	{
// 		ft_printf("%c", str[k]);
// 		(k)++;
// 	}
// 	if (str[k] == '\0')
// 	{
// 		printf("UNCLOSED SINGLE QOUTE!\n");
// 		return (NULL);
// 	}
// 	if (str[(k) + 1] == '\"')
// 	{
// 		(*i )= k;
// 		str1=extract_quotes(str, i, j, type);
// 		free(str1);
// 	}
// 	else if (str[(k) + 1] == '\'')
// 	{
// 		(*i )= k;
// 		str1 = extract_quotes1(str, i, j, type);
// 		free(str1);
// 	}
// 	while (str[*i] != '|' && str[*i] != '>' && str[*i] != '<' && str[*i] != ' '
// 		&& str[*i] != '\0')
// 	{
// 		(k)++;
// 	}
	
// 	(*i )= k;
// 	rstr = NULL;
// 	rstr = trim_my_token(str, j, ((*i) - 1));
// 	return (rstr);
// }

char	*extract_quotes(char *str, int *i, int j, t_type *type)
{
	char	*rstr;
	char *str1;
	*type = WORD;
	(*i)++;
	while (str[*i] != '\0' && str[*i] != '\"')
	{
		(*i)++;
	}
	if (str[*i] == '\0')
	{
		printf("UNCLOSED DOUBLE QOUTES!\n");
		return (NULL);
	}
	// if (str[(*i)++] == '\"')
	// {
	// 	(*i)++;
	// 	ft_printf("%c", str[(*i)]);
	// }
	if (str[(*i) + 1] == '\"')
	{
		(*i)++;
		str1 = extract_quotes(str, i, j, type);
		free(str1);
		
	}
	if (str[(*i) + 1] == '\'')
	{
		(*i)++;
		str1=extract_quotes1(str, i, j, type);
		free(str1);
	}
	if(str[(*i)] != '|' && str[(*i) ] != '>' && str[(*i)] != '<' && str[(*i)] != ' ')
	{
		str1 =extract_cmd(str, i, j, type);
			free(str1);
		rstr = trim_my_token(str, j, ((*i) - 1));
		return (rstr);
	}
	// if (str[(*i) + 1] == '|')
	// {
	// 	str1 = extract_pipe(str, i, j, type);
	// 	free(str1);
	// 	(*i)++;

	// }
	// while (str[*i] != '|' && str[*i] != '>' && str[*i] != '<' && str[*i] != ' '
	// 	&& str[*i] != '\0')
	// {
	// 	(*i)++;
	// 	rstr = NULL;
	// 	rstr = trim_my_token(str, j, ((*i) - 1));
	// 	return (rstr);
	// }
	
	rstr = NULL;
	rstr = trim_my_token(str, j, ((*i) - 1));
	return (rstr);
}
char	*extract_quotes1(char *str, int *i, int j, t_type *type)
{
	char	*rstr;
	char *str1;
	*type = WORD;
	ft_printf("%c", str[(*i)]);
	(*i)++;
	// if (str[(*i)] == '\'')
	// 	(*i)++;
	ft_printf("in the single\n");
	while (str[*i] != '\0' && str[*i] != '\'')
	{
		(*i)++;
	}
	if (str[*i] == '\0')
	{
		printf("UNCLOSED SINGLE QOUTE!\n");
		return (NULL);
	}
	// if (str[(*i)] == '\'')
	// 	(*i)++;
	// if (str[(*i)++] == '\'')
	// {
	// 	(*i)++;
	// }
	if(str[(*i)] != '|' && str[(*i)] != '>' && str[(*i)] != '<' && str[(*i)] != ' ')
	{
		str1 =extract_cmd(str, i, j, type);
		free(str1);
		rstr = trim_my_token(str, j, ((*i) - 1));
		return (rstr);
	}
	if (str[(*i) + 1] == '\"')
	{
		(*i)++;
		str1=extract_quotes(str, i, j, type);
		free(str1);
	}
	if (str[(*i) + 1] == '\'')
	{
		(*i)++;
		str1 = extract_quotes1(str, i, j, type);
		free(str1);
	}
	// if (str[(*i) + 1] == '|')
	// {
	// 	str1 = extract_pipe(str, i, j, type);
	// 	free(str1);
	// 	(*i)++;
	// 	rstr = trim_my_token(str, j, ((*i) - 1));
	// 	return (rstr);

	// }
	
	
	// while (str[*i] != '|' && str[*i] != '>' && str[*i] != '<' && str[*i] != ' '
	// 	&& str[*i] != '\0')
	// {
	// 	(*i)++;
	// 	rstr = NULL;
	// 	rstr = trim_my_token(str, j, ((*i) - 1));
	// 	return (rstr);
	// }
	
	rstr = NULL;
	rstr = trim_my_token(str, j, ((*i) - 1));
	return (rstr);
}

char	*extract_pipe(char *str, int *i, int j, t_type *type)
{
	char	*rstr;

	*type = PIPE;
	rstr = NULL;
	rstr = trim_my_token(str, j, ((*i)));
	(*i)++;
	return (rstr);
}
char	*extract_redirectin(char *str, int *i, int j, t_type *type)
{
	char	*rstr;

	*type = REDIRECTION_IN;
	rstr = NULL;
	rstr = trim_my_token(str, j, ((*i)));
	(*i)++;
	return (rstr);
}
char	*extract_redirectout(char *str, int *i, int j, t_type *type)
{
	char	*rstr;

	*type = REDIRECTION_OUT;
	rstr = NULL;
	rstr = trim_my_token(str, j, ((*i)));
	(*i)++;
	return (rstr);
}
char	*extract_appendin(char *str, int *i, int j, t_type *type)
{
	char	*rstr;

	*type = REDIRECTION_APPEND;
	rstr = NULL;
	rstr = trim_my_token(str, j, ((*i) + 1));
	(*i) += 2;
	return (rstr);
}
char	*extract_heredoc(char *str, int *i, int j, t_type *type)
{
	char	*rstr;

	*type = REDIRECTION_HEREDOC;
	rstr = NULL;
	rstr = trim_my_token(str, j, ((*i) + 1));
	(*i) += 2;
	return (rstr);
}

char	*extract_cmd(char *str, int *i, int j, t_type *type)
{
	char	*rstr;
	char	*tracker;

	tracker = NULL;
	*type = WORD;
	(*i)++;
	while (str[*i] != '\0' && str[*i] != '|' && str[*i] != '>' && str[*i] != '<'
		&& str[*i] != ' ')
	{
		if (str[*i] == '\'')
		{
			tracker = extract_quotes1(str, i, j, type);
			if (tracker == NULL)
				return (NULL);
			free(tracker);
		}
		else if (str[*i] == '\"')
		{
			tracker = extract_quotes(str, i, j, type);
			if (tracker == NULL)
				return (NULL);
			free(tracker);
		}
		else
			(*i)++;
	}
	rstr = trim_my_token(str, j, ((*i) - 1));
	return (rstr);
}

char	*extract_token(char *str, int *i, t_type *type)
{
	int		j;
	char	*rstr;

	j = *i;
	if (str[*i] == '\"')
		rstr = extract_quotes(str, i, j, type);
	else if (str[*i] == '\'')
		rstr = extract_quotes1(str, i, j, type);
	else if (str[*i] == '|')
		rstr = extract_pipe(str, i, j, type);
	else if (str[*i] == '>' && str[(*i) + 1] != '>')
		rstr = extract_redirectout(str, i, j, type);
	else if (str[*i] == '<' && str[(*i) + 1] != '<')
		rstr = extract_redirectin(str, i, j, type);
	else if (str[*i] == '>' && str[(*i) + 1] == '>')
		rstr = extract_appendin(str, i, j, type);
	else if (str[*i] == '<' && str[(*i) + 1] == '<')
		rstr = extract_heredoc(str, i, j, type);
	else
		rstr = extract_cmd(str, i, j, type);
	return (rstr);
}
void	tokenize_input(t_minishell *mini, char *inputstr)
{
	int		i;
	char	*tokenstr;
	t_type	type;

	tokenstr = NULL;
	i = 0;
	type = -1;
	if(inputstr == NULL || inputstr[0] == '\0')
		return;
	while (inputstr[i] != '\0')
	{
		while (inputstr[i] == ' ')
		{
			i++;
		}
		if (inputstr[i] == '\0')
			break ;
		tokenstr = extract_token(inputstr, &i, &type);
		if (tokenstr != NULL)
		{
			mini->head = pushtoback(mini->head, tokenstr, type);
			free(tokenstr);
		}
	}
	// printlinkedlist_tok(mini->head);
	// freelinkedlist_tok(mini->head);
}

void	swap_nodes(t_env *a, t_env *b)
{
	char	*temp_string;

	temp_string = a->string;
	a->string = b->string;
	b->string = temp_string;
}

void	bubble_sort_list(t_env *head)
{
	int		swapped;
	t_env	*ptr1;
	t_env	*lptr;

	lptr = NULL;
	// Ensure the list is not empty or has only one element
	if (head == NULL || head->next == NULL)
		return ;
	// Flag to determine if the list was swapped
	swapped = 1;
	// Continue sorting until no swaps are made
	while (swapped)
	{
		swapped = 0; // Reset swapped flag
		ptr1 = head; // Start from the head of the list
		// Traverse the list up to the end, excluding the already sorted portion
		while (ptr1->next != lptr)
		{
			// Compare and swap nodes if needed
			if (strcmp(ptr1->string, ptr1->next->string) > 0)
			{
				swap_nodes(ptr1, ptr1->next);
				swapped = 1; // Set swapped flag to true
			}
			ptr1 = ptr1->next; // Move to the next node
		}
		lptr = ptr1; // Update the end boundary for the next pass
	}
	printlinkedlist_export(head);
}

void	init_env(t_minishell *mini, char **env)
{
	int	i;

	i = 0;
	if (env == NULL)
	{
		return ;
	}
	else
	{
		while (env[i] != NULL)
		{
			mini->env = pushtoback_env(mini->env, env[i]);
			i++;
		}
	}
}
void	free_mini(t_minishell *mini)
{
	freelinkedlist_ev(mini->env);
	// freelinkedlist_tok(mini->head);
	free_tree(mini->tree);
	free(mini);
}

void	resetfd(t_minishell *mini)
{
	dup2(mini->infd, STDIN);
	dup2(mini->outfd, STDOUT);
}
int main(int ac, char **av, char **env)
{
    (void)ac;
    (void)av;
    char        *input;
    t_minishell *mini;
    
    
	int		pipefd[2];
	int  pid;

	while (1)
    {
		pipefd[0] = STDIN_FILENO;
		pipefd[1] = STDOUT_FILENO;

		input = readline("Minishell > ");
        if (!input)
            break;
			mini = init_minishell();
			init_env(mini, env);
		tokenize_input(mini, input);
        quotes(mini->head, mini->env);
		rearrange(&(mini->head));
		mini->tree = buildtree(mini->head);
		pid = fork();
		if (pid == 0)  // Child process
		{
			execute(mini, mini->tree, pipefd);
            exit(0);  // Ensure the child process exits after executing the command
		}
		else if (pid > 0)  // Parent process
		{
			waitpid(pid, NULL, 0);  // Wait for the child process to finish
		}
		else  // Fork failed
		{
			perror("fork");
			exit(1);
		}
		
        add_history(input);
        free(input); // Freeing the memory allocated by readline
		free_mini(mini);
    }

    // Cleanup code if necessary
    return 0;
}

// int	main(int argc, char **argv, char **env)
// {
// 	t_minishell	*mini;
// 	char		*s1;
// 	char		*s2[] = {"export", "name=lolo", NULL};
// 	char		*s3[] = {"export", "nana=soso", NULL};

// 	// char		*cd[] = {"cd", "includes/hi"};
// 	// char		*cd1[] = {"cd", "/"};
// 	// char		*cd2[] = {"cd", "-"};
// 	// char *s3[]={"echo","$name",NULL};
// 	// char		*echo[] = {"echo", "shkj\"sfkdldf", "dd\"fjkdhkjash\"",
// 	// "hell\"saj",
// 	// 			NULL};
// 	// t_env		*new;
// 	mini = init_minishell();
// 	(void)argc;
// 	(void)argv;
// 	// char *cd3[]={"cd",".."};
// 	init_env(mini, env);
// 	// s1 = "a b >> k >> e f  j u l > j q p  s < a p q d >> j q  l  k q w  >> s a f g h << k  p q";
// 	// // char *s1="\'asd\'asdasda|<\'>sdasd\"asdasdasd\'asdasd\"a\"";
// 	// s1= "\'hi   there\'$USER\" cklsj\"\'\'$USER\"HELLO|  WORLD\"\"\" \"\'kldsd \'\"$USER";
// 	s1 = "echo hi | echo hi\"\'$USER\'\"\'$USER\'";
// 	// s1 = "\" js\" \"hi\"";
// 	// char *s1="   << ";
// 	// printf("\n");
// 	// printlinkedlist_tok(mini->head);
// 	// new = duplicate_env_list(mini);
// 	// ft_pwd();
// 	// ft_cd(cd3, mini);
// 	// ft_pwd();
// 	// ft_cd(cd1, mini);
// 	// ft_pwd();
// 	// ft_cd(cd3, mini);
// 	// ft_pwd();
// 	// ft_cd(cd2, mini);
// 	// ft_pwd();
// 	// ft_cd(cd2, mini);
// 	// ft_pwd();
// 	// ft_pwd();
// 	// ft_pwd();
// 	// ft_echo(echo);
// 	// char		*export[] = {"export", "PATH", NULL};
// 	// char		*export1[] = {"export", NULL};
// 	// char		*export2[] = {"export", "hithere=", NULL};
// 	// char		*export3[] = {"export", "kkkkkkkkkkkkkkkk", NULL};
// 	// ft_export(export, mini);
// 	// ft_env(mini);
// 	// printf("\n\n\n\n");
// 	ft_export(s2, mini);
// 	ft_export(s3, mini);
// 	// printf("\n\n\n\n");
// 	printlinkedlist_env(mini->env);
// 	tokenize_input(mini, s1);
// 	// printlinkedlist_tok(mini->head);
// 	// freelinkedlist_tok(mini->head);
// 	quotes(mini->head, mini->env);
// 	printlinkedlist_tok(mini->head);
// 	// freelinkedlist_tok(mini->head);
// 	// ft_printf("\n\n\n\n");
// 	// t_node *head = mini->head;
// 	// while (head)
// 	// {
// 	// 	ft_printf("%s\n", head->string);
// 	// 	head = head->next;
// 	// }
// 	// printf("\n\n\n\n");
// 	// ft_export(export2, mini);
// 	// ft_env(mini);
// 	// printf("\n\n\n\n");
// 	// ft_export(export1, mini);
// 	// ft_export(export3, mini);
// 	// ft_env(mini);
// 	// printf("\n\n\n\n");
// 	// ft_export(export1, mini);
// 	// exit(0);
// 	// bubble_sort_list(new);
// 	// printlinkedlist_env(new);
// 	// printlinkedlist_env(mini->env);
// 	// printlinkedlist_tok(mini->head);
// 	// freelinkedlist_ev(new);
// 	rearrange(&(mini->head));
// 	mini->tree = buildtree(mini->head);
// 	// printf("ooo\n");
// 	// printf("\n");
// 	// leftordertraversal(mini->tree);
// 	// ft_printf("hhhhhhhhhhhhhhhhhhhhhhhhhhhh %d",type_exists(mini->tree,
// 	// REDIRECTION_IN));
// 	// int pid=fork();
// 	// if(!pid)
// 	// 		int fdin = STDIN_FILENO;  // Standard input
// 	// int fdout = STDOUT_FILENO; // Standard output
// 	// int		pipefd[2]= {STDIN_FILENO,STDOUT_FILENO};
// 	// Call execution with pointers to fdin and fdout
// 	// execute(mini, mini->tree, pipefd[0] ,pipefd);
// 	// execute(mini, mini->tree, pipefd);
// 	// else wait(&pid);
// 	// free_tree(root);
// 	free_mini(mini);
// 	return (0);
// }
