/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/25 18:59:06 by hshehab           #+#    #+#             */
/*   Updated: 2024/08/31 17:40:59 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "../ftprint/ft_printf.h"
# include "../getnextline/get_next_line.h"
# include "../libft/libft.h"
# include <aio.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/time.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <time.h>
# include <unistd.h>
# define STDIN 0
# define STDOUT 1
# define STDERR 2

typedef enum s_type
{
	WORD,
	PIPE,
	REDIRECTION_IN,
	REDIRECTION_OUT,
	REDIRECTION_APPEND,
	REDIRECTION_HEREDOC,
	ENV_VAR,
}						t_type;

typedef struct s_execution_organiser
{
	int					current_pipe;
	int					input_fd;
	int					output_fd;
	int					input_file_count;
	int					output_file_count;
	int					pipes_count;
	int					has_in_file;
	int					has_out_file;
	int					is_redir_pipe;
	int					heredoc;
	int					child_count;
	int					heredoc_second;
}						t_execution_organiser;

typedef enum e_file_type
{
	UNSET,
	EXECUTABLE,
	DONE,
	OUT,
	OUT_APPEND,
	IN,
	IN_APPEND,
}						t_file_type;

typedef struct s_treenode
{
	t_type				type;
	int					marked;
	t_file_type			file_type;
	char				**value;
	struct s_treenode	*left;
	struct s_treenode	*right;
}						t_treenode;

typedef struct s_node
{
	struct s_node		*next;
	struct s_node		*previous;
	char				*string;
	t_type				type;
}						t_node;

typedef struct s_env
{
	char				*string;
	struct s_env		*next;
}						t_env;

typedef struct s_minishell
{
	t_env				*env;
	t_node				*head;
	int					infd;
	int					outfd;
	t_treenode			*tree;
}						t_minishell;

typedef struct s_stat
{
	dev_t				st_dev;
	ino_t				st_ino;
	mode_t				st_mode;
	nlink_t				st_nlink;
	uid_t				st_uid;
	gid_t				st_gid;
	dev_t				st_rdev;
	off_t				st_size;
	long				st_blksize;
	blkcnt_t			st_blocks;
}						t_stat;

typedef struct s_strlist
{
	char				c;
	struct s_strlist	*next;
}						t_strlist;

int						ft_pwd(void);
int						ft_cd(char **path, t_minishell *mini);
int						ft_echo(char **command);
t_minishell				*init_minishell(void);
void					printlinkedlist_tok(t_node *head);
void					printlinkedlist_env(t_env *head);
void					freelinkedlist_ev(t_env *head);
t_env					*createnode_env(char *str);
void					freelinkedlist_tok(t_node *head);
t_env					*pushtoback_env(t_env *head, char *str);
t_env					*duplicate_env_list(t_minishell *mini);
t_node					*createnode(char *str, t_type type);
t_node					*pushtoback(t_node *head, char *str, t_type type);
char					*trim_my_token(char *src, int j, int i);
char					*extract_quotes(char *str, int *i, int j, t_type *type);
char					*extract_quotes1(char *str, int *i, int j,
							t_type *type);
char					*extract_pipe(char *str, int *i, int j, t_type *type);
char					*extract_redirectin(char *str, int *i, int j,
							t_type *type);
char					*extract_redirectout(char *str, int *i, int j,
							t_type *type);
char					*extract_appendin(char *str, int *i, int j,
							t_type *type);
char					*extract_heredoc(char *str, int *i, int j,
							t_type *type);
char					*extract_cmd(char *str, int *i, int j, t_type *type);
char					*extract_token(char *str, int *i, t_type *type);
void					tokenize_input(t_minishell *mini, char *inputstr);
void					swap_nodes(t_env *a, t_env *b);
void					bubble_sort_list(t_env *head);
void					init_env(t_minishell *mini, char **env);
void					free_mini(t_minishell *mini);
void					resetfd(t_minishell *mini);
int						ft_pwd(void);
char					*get_env_path(const char *location, t_minishell *mini,
							int size);
int						update_old_pwd(t_minishell *mini,
							const char *currentpwd);
int						go_to_home(t_minishell *mini);
int						go_back(t_minishell *mini);
int						go_to_last(t_minishell *mini);
int						ft_cd(char **path, t_minishell *mini);
int						no_new_line(char *s);
void					print_echo_arg(char *str);
int						ft_echo(char **command);
int						ft_export(char **command, t_minishell *mini);
int						ft_env(t_minishell *mini);
t_treenode				*buildtree(t_node *head);
void					leftordertraversal(t_treenode *root);
void					rearrange(t_node **head);
int						thereispipe(t_node *head);
void					split_token_list(t_node *head, t_node **left,
							t_node **right, t_node *min);
t_treenode				*create_treenode(t_type type);
void					free_tree(t_treenode *root);
t_treenode				*buildtree(t_node *head);
t_treenode				*create_tree_node_if_no_special(t_node *head);
t_node					*find_min_redirection(t_node *head);
void					split_token_list(t_node *head, t_node **left,
							t_node **right, t_node *min);
int						thereispipe(t_node *head);
int						thereisred(t_node *head);
void					process_type_less_equal_2(t_node **ptr,
							t_node **newlist);
void					process_type_greater_2(t_node **ptr, t_node **newlist);
void					clean_and_update_head(t_node **head, t_node *newlist);
void					rearrange(t_node **head);
int						listlength(t_node *head);
char					**joinlist(t_node *head);
int						count_rows(char **matrix);
char					**copymatrix1(char **oldmatrix);
int						find_mode(t_type type);
int						listlength1(t_env *head);
char					**joinlist1(t_env *head);
int						execution_helper(t_minishell *mini, t_treenode *root,
							int input, int *pipefd);
int						is_redir_type(t_type type);
int						type_exists(t_treenode *root, t_type type);
int	execute_helper1(t_minishell *mini, t_treenode *root, int *parentpipe);
int						update_pwd(t_minishell *mini, const char *currentpwd);
size_t					find_equal_sign_index(char *str);
char					*create_header(char *str, size_t index);
int						foundenv(char *str, t_env *env);
int						is_valid_env_name(char *str);
t_treenode				*last_input(t_treenode *root);
t_treenode				*last_output(t_treenode *root);
int	execute(t_minishell *mini, t_treenode *root, int *parentpipe);
// t_strlist				*create_char_node(char x);
// int						add_char_node(t_strlist **ptr, char x);
// int						remove_char_node(t_strlist **head, t_strlist *remove);
// char					*lltostr(t_strlist *head);
// t_strlist				*str_to_ll(char *str);
// void					freee(void *ptr);
// void					free_strlist(t_strlist *head);
// void					print_charll(t_strlist *head);
// void					quotations(t_node *head, t_env *env);
// // void					dealing_with_quot(t_node *head, t_env *env);
// // void					expand(t_strlist *head, t_strlist *first, t_strlist *second, t_env *env);
// // char					*returnvar(char *str, t_env *head);
void	quotes(t_node *head, t_env *env);
char	*expand(char *str, t_env *env);
char *returnvar(char *str, t_env *head);


#endif
