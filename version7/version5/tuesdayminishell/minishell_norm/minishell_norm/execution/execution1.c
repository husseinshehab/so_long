/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/22 14:36:32 by hshehab           #+#    #+#             */
/*   Updated: 2024/08/31 17:39:01 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	open_file(char *filename, int flags, mode_t mode)
{
	int	fd;

	fd = open(filename, flags, mode);
	if (fd < 0)
	{
		ft_printf(" %s ", filename);
		perror("Error opening file ");
	}
	return (fd);
}

int	check_tree(t_treenode *root)
{
	int	fd;

	while (root)
	{
		if (root->type == REDIRECTION_OUT)
		{
			if (root->right->type == WORD)
			{
				fd = open_file(root->right->value[0], O_WRONLY | O_TRUNC, 0666);
			}
			else
			{
				fd = open_file(root->right->left->value[0], O_WRONLY | O_TRUNC,
						0666);
			}
		}
		else if (root->type == REDIRECTION_IN)
		{
			if (root->right->type == WORD)
			{
				fd = open_file(root->right->value[0], O_RDONLY, 0);
			}
			else
			{
				fd = open_file(root->right->left->value[0], O_RDONLY, 0);
			}
		}
		else if (root->type == REDIRECTION_APPEND)
		{
			if (root->right->type == WORD)
			{
				fd = open_file(root->right->value[0],
						O_WRONLY | O_CREAT | O_APPEND, 0666);
			}
			else
			{
				fd = open_file(root->right->left->value[0],
						O_WRONLY | O_CREAT | O_APPEND, 0666);
			}
		}
		// Check if the file was successfully opened
		if (fd < 0)
		{
			return (-1);
		}
		// Close the file descriptor to avoid leaks
		close(fd);
		root = root->right;
	}
	return (1);
}
// int	execution_helper(t_minishell *mini, t_treenode *root, int input,
// 		int *pipefd)
// {
// 	t_treenode	*lastin;

// 	lastin = NULL;
// 	if (check_tree(root) == -1)
// 		return (-1);
// 	if (type_exists(root, REDIRECTION_IN))
// 	{
// 		close(pipefd[1]);
// 		lastin = last_input(root);
// 		if (lastin->right->left)
// 		{
// 			input = open(lastin->right->left->value[0],
// 					find_mode(lastin->type));
// 		}
// 		else
// 		{
// 			input = open(lastin->right->value[0], find_mode(lastin->type));
// 		}
// 		if (input < 0)
// 		{
// 			perror("Error opening input file");
// 			return (-1);
// 		}
// 	}
// 	if (type_exists(root, REDIRECTION_OUT) || type_exists(root,
// 			REDIRECTION_APPEND))
// 	{
// 		close(pipefd[0]);
// 		lastin = last_output(root);
// 		if (lastin->right->left)
// 		{
// 			pipefd[1] = open(lastin->right->left->value[0],
// 					find_mode(lastin->type));
// 		}
// 		else
// 		{
// 			pipefd[1] = open(lastin->right->value[0], find_mode(lastin->type));
// 		}
// 		if (pipefd[1] < 0)
// 		{
// 			perror("Error opening output file");
// 			return (-1);
// 		}
// 	}
// 	if (pipefd[1] != 1)
// 	{
// 		if (dup2(pipefd[1], 1) < 0)
// 		{
// 			perror("dup2 failed adasdsa");
// 			return (-1);
// 		}
// 	}
// 	if (input != 0)
// 		if (dup2(input, 0) < 0)
// 		{
// 			perror("dup2 failed input");
// 			return (-1);
// 		}
// 	execve(ft_strjoin("/bin/", root->left->value[0]), root->left->value,
// 		joinlist1(mini->env));
// 	perror("execve failed");
// 	return (-1);
// }

// int	execute(t_minishell *mini, t_treenode *root, int input, int *pipefd)
// {
// 	int	newfd[2];
// 	int	pid;

// 	if (!root)
// 		return (0);
// 	if (root->type == PIPE)
// 	{
// 		if (pipe(newfd) < 0)
// 		{
// 			perror("pipe failed");
// 			return (-1);
// 		}
// 		pid = fork();
// 		if (pid < 0)
// 		{
// 			perror("fork failed");
// 			return (-1);
// 		}
// 		if (pid == 0)
// 		{
// 			close(newfd[0]);
// 			if (is_redir_type(root->left->type))
// 			{
// 				execution_helper(mini, root->left, input, newfd);
// 			}
// 			else
// 			{
// 				if (dup2(input, 0) < 0 || dup2(newfd[1], 1) < 0)
// 				{
// 					perror("dup2 failed");
// 					exit(1);
// 				}
// 				close(newfd[1]);
// 				execve(ft_strjoin("/bin/", root->left->value[0]),
// 					root->left->value, joinlist1(mini->env));
// 				perror("execve failed");
// 				exit(1);
// 			}
// 		}
// 		else
// 		{
// 			close(newfd[1]);
// 			wait(NULL);
// 			execute(mini, root->right, newfd[0], newfd);
// 		}
// 	}
// 	else if (is_redir_type(root->type))
// 	{
// 		execution_helper(mini, root, input, pipefd);
// 	}
// 	else
// 	{
// 		if (dup2(input, 0) < 0)
// 		{
// 			perror("dup2 failed");
// 			return (-1);
// 		}
// 		execve(ft_strjoin("/bin/", root->value[0]), root->value,
// 			joinlist1(mini->env));
// 		perror("execve failed");
// 		return (-1);
// 	}
// 	return (0);
// }

// int	execution_helper2(t_minishell *mini, t_treenode *root, int *parentpipe,
// 		int *newpipe)
// {
// 	t_treenode	*lastin;

// 	lastin = NULL;
// 	if (check_tree(root) == -1)
// 		return (-1);
// 	if (type_exists(root, REDIRECTION_IN))
// 	{
// 		close(parentpipe[1]);
// 		lastin = last_input(root);
// 		if (lastin->right->left)
// 		{
// 			parentpipe[0] = open(lastin->right->left->value[0],
// 					find_mode(lastin->type));
// 		}
// 		else
// 		{
// 			parentpipe[0] = open(lastin->right->value[0],
// 					find_mode(lastin->type));
// 		}
// 		if (parentpipe[0] < 0)
// 		{
// 			perror("Error opening input file");
// 			return (-1);
// 		}
// 	}
// 	if (type_exists(root, REDIRECTION_OUT) || type_exists(root,
// 			REDIRECTION_APPEND))
// 	{
// 		close(parentpipe[1]);
// 		lastin = last_output(root);
// 		if (lastin->right->left)
// 		{
// 			newpipe[1] = open(lastin->right->left->value[0],
// 					find_mode(lastin->type));
// 		}
// 		else
// 		{
// 			newpipe[1] = open(lastin->right->value[0], find_mode(lastin->type));
// 		}
// 		if (newpipe[1] < 0)
// 		{
// 			perror("Error opening output file");
// 			return (-1);
// 		}
// 	}
// 	if (dup2(newpipe[1], parentpipe[1]) < 0)
// 	{
// 		perror("dup2 failed adasdsa");
// 		return (-1);
// 	}
// 	if (dup2(newpipe[0], parentpipe[0]) < 0)
// 	{
// 		perror("dup2 failed input");
// 		return (-1);
// 	}
// 	execve(ft_strjoin("/bin/", root->left->value[0]), root->left->value,
// 		joinlist1(mini->env));
// 	perror("execve failed");
// 	return (-1);
// }

// int	execute_helper1(t_minishell *mini, t_treenode *root, int *parentpipe)
// {
// 	int	newfd[2];
// 	int	pid;

// 	if (!root)
// 		return (0);
// 	if (root->type == PIPE)
// 	{
// 		if (pipe(newfd) < 0)
// 		{
// 			perror("pipe failed");
// 			return (-1);
// 		}
// 		pid = fork();
// 		if (pid < 0)
// 		{
// 			perror("fork failed");
// 			return (-1);
// 		}
// 		if (pid == 0)
// 		{
// 			close(newfd[0]);
// 			if (is_redir_type(root->left->type))
// 			{
// 				execution_helper(mini, root->left, parentpipe, newfd);
// 			}
// 			else
// 			{
// 				if (dup2(parentpipe[0], 0) < 0 || dup2(newfd[1], 1) < 0)
// 				{
// 					perror("dup2 failed");
// 					exit(1);
// 				}
// 				close(newfd[1]);
// 				execve(ft_strjoin("/bin/", root->left->value[0]),
// 					root->left->value, joinlist1(mini->env));
// 				perror("execve failed");
// 				exit(1);
// 			}
// 		}
// 		else
// 		{
// 			close(newfd[1]);
// 			wait(NULL);
// 			execute(mini, root->right, newfd);
// 		}
// 	}
// 	else if (is_redir_type(root->type))
// 	{
// 		execution_helper(mini, root, parentpipe, newfd);
// 	}
// 	else
// 	{
// 		if (dup2(parentpipe[0], 0) < 0)
// 		{
// 			perror("dup2 failed");
// 			return (-1);
// 		}
// 		execve(ft_strjoin("/bin/", root->value[0]), root->value,
// 			joinlist1(mini->env));
// 		perror("execve failed");
// 		return (-1);
// 	}
// 	return (0);
// }

// int	execute(t_minishell *mini, t_treenode *root, int *parentpipe)
// {
// 	if (!is_redir_type(root))
// 	{
// 		execve(ft_strjoin("/bin/", root->value[0]), root->value,
// 			joinlist1(mini->env));
// 		return (1);
// 	}
// 	execute_helper1(mini, root, parentpipe);
// 	return (1);
// }
int	execution_helper2(t_minishell *mini, t_treenode *root, int *parentpipe,
		int *newpipe)
{
	t_treenode	*lastin;
	t_treenode	*lastout;
	int			fd;

	lastin = NULL;
	lastout = NULL;
	if (check_tree(root) == -1)
		return (-1);
	// Handle input redirection
	if (type_exists(root, REDIRECTION_IN))
	{
		// close(parentpipe[1]);  // Close unused write end
		lastin = last_input(root);
		if (lastin->right->left)
			ft_printf("last in :%s\n", root->right->left->value[0]);
		else
			ft_printf("last in :%s\n", root->right->value[0]);
		fd = (lastin->right->left) ? open(lastin->right->left->value[0],
				find_mode(lastin->type)) : open(lastin->right->value[0],
				find_mode(lastin->type));
		if (fd < 0)
		{
			perror("Error opening input file");
			return (-1);
		}
		dup2(fd, 0); // Redirect stdin to input file
						// close(fd);
	}
	else
	{
		if (parentpipe[0] != 0)
			dup2(parentpipe[0], 0); // Redirect stdin from parent pipe
	}
	// Handle output redirection
	if (type_exists(root, REDIRECTION_OUT) || type_exists(root,
			REDIRECTION_APPEND))
	{
		// close(newpipe[0]);  // Close unused read end
		ft_printf("*************************");
		lastout = last_output(root);
		ft_printf("last out type :%d\n", root->type);
		if (lastout->right->left)
			ft_printf("last out :%s\n", root->right->left->value[0]);
		else
			ft_printf("last out :%s\n", root->right->value[0]);
		fd = (lastout->right->left) ? open(lastout->right->left->value[0],
				O_WRONLY | O_CREAT | O_TRUNC ): open(lastout->right->value[0],
				O_WRONLY | O_CREAT | O_TRUNC);
		if (fd < 0)
		{
			perror("Error opening output file");
			return (-1);
		}
		dup2(fd, 1); // Redirect stdout to output file
						// close(fd);
	}
	else
	{
		dup2(newpipe[1], 1); // Redirect stdout to new pipe
	}
	// Execute the command
	execve(ft_strjoin("/bin/", root->left->value[0]), root->left->value,
		joinlist1(mini->env));
	perror("execve failed");
	return (-1);
}
int	execute_helper1(t_minishell *mini, t_treenode *root, int *parentpipe)
{
	int	newfd[2];
	int	pid;

	if (!root)
		return (0);
	if (root->type == PIPE)
	{
		if (pipe(newfd) < 0)
		{
			perror("pipe failed");
			return (-1);
		}
		pid = fork();
		if (pid < 0)
		{
			perror("fork failed");
			return (-1);
		}
		if (pid == 0)
		{
			// Child process
			close(newfd[0]); // Close unused read end
			if (is_redir_type(root->left->type))
			{
				execution_helper2(mini, root->left, parentpipe, newfd);
			}
			else
			{
				dup2(parentpipe[0], 0); // Redirect stdin
				dup2(newfd[1], 1);      // Redirect stdout
				close(parentpipe[0]);   // Close unused end
				close(newfd[1]);
				execve(ft_strjoin("/bin/", root->left->value[0]),
					root->left->value, joinlist1(mini->env));
				perror("execve failed");
				exit(1); // Ensure child exits on failure
			}
		}
		else
		{
			// Parent process
			close(newfd[1]); // Close unused write end
			wait(NULL);      // Wait for child process
			// Continue with the right subtree
			if (root->right)
			{
				if (root->right->type == PIPE)
				{
					execute_helper1(mini, root->right, newfd);
				}
				else
				{
					int saved_fd = dup(0); // Save current stdin
					dup2(newfd[0], 0);     // Redirect stdin from the pipe
					execute_helper1(mini, root->right, parentpipe);
					dup2(saved_fd, 0); // Restore stdin
					close(saved_fd);
				}
			}
		}
	}
	else if (is_redir_type(root->type))
	{
		execution_helper2(mini, root, parentpipe, newfd);
	}
	else
	{
		dup2(parentpipe[0], 0); // Redirect stdin
		execve(ft_strjoin("/bin/", root->value[0]), root->value,
			joinlist1(mini->env));
		perror("execve failed");
		return (-1);
	}
	return (0);
}
int	execute(t_minishell *mini, t_treenode *root, int *parentpipe)
{
	if (!root)
		return (-1);
	if (root->type == WORD)
	{
		execve(ft_strjoin("/bin/", root->value[0]), root->value,
			joinlist1(mini->env));
		perror("execve failed");
		return (-1);
	}
	return (execute_helper1(mini, root, parentpipe));
}