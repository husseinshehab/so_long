#include "../includes/minishell.h"

int	is_redir_type(t_type type)
{
	return (type == REDIRECTION_APPEND || type == REDIRECTION_HEREDOC
		|| type == REDIRECTION_IN || type == REDIRECTION_OUT);
}

int	find_mode(t_type type)
{
    if (type == REDIRECTION_IN)
        return (O_RDONLY);
	else if (type == REDIRECTION_OUT)
        return (O_WRONLY | O_CREAT | O_TRUNC);
    else if (REDIRECTION_APPEND)
        return (O_WRONLY | O_CREAT | O_APPEND);
    else if (REDIRECTION_HEREDOC)
        return (O_RDWR);
    else
        return (-1);
}

int type_exists(t_treenode *root, t_type type)
{
    if (!root)
        return 0;
    if (root -> type == type)
        return (1);
    return (type_exists(root->left , type) || type_exists(root->right , type));
}

t_treenode *last_input(t_treenode *root)
{
    t_treenode  *ptr;

    ptr = NULL;
    while(root)
    {
        if(root->type == REDIRECTION_IN)
            ptr = root;
        root = root->right;
    }
    return (ptr);
}

t_treenode *last_output(t_treenode *root)
{
    t_treenode  *ptr;

    ptr = NULL;
    while(root)
    {
        if(root->type == REDIRECTION_OUT || root->type == REDIRECTION_APPEND)
            ptr = root;
        root = root->right;
    }
    return (ptr);
}
