/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/07 11:31:06 by hshehab           #+#    #+#             */
/*   Updated: 2024/07/23 19:18:43 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H
# include "../mlx/mlx.h"
# include "../mlx/mlx_int.h"
# include "../ftprint/ft_printf.h"
# include "../getnextline/get_next_line.h"
# include <sys/time.h>
# include <time.h>
# include <aio.h>
# include <stdio.h>
# include <unistd.h>
# include <stdint.h>

typedef struct s_img1
{
	void	*img_floor;
	void	*img_closeddoor;
	void	*img_opendoor;
	void	*img_coin;
	void	*img_player;
	void	*img_wall;
	void	*img_enemy;
	int		height;
	int		width;
	char	*player;
	char	*floor;
	char	*wall;
	char	*opendoor;
	char	*closeddoor;
	char	*coin;
	char	*enemy;
}	t_img1;

typedef struct s_cnt
{
	char	exit;
	char	coin;
	char	player;
	char	wall;
	char	space;
	char	enemy;
	int		count_p;
	int		count_e;
	int		count_c;
}	t_cnt;

typedef struct t_pos
{
	int			x;
	int			y;
	int			ex[5];
	int			ey[5];
	uint64_t	time;
}	t_pos;

typedef struct s_data
{
	void	*mlx_ptr;
	void	*mlx_win;
	int		width;
	int		height;
	char	**map;
	t_cnt	content;
	t_img1	img;
	t_pos	pos;
	int		count;
}	t_data;

uint64_t	gettime1(void);
void		setcontent(t_data *data);
int			on_destroy(t_data *data);
int			end(t_data *data);
void		render_right_enemy(t_data *data, int j);
void		render_left_enemy(t_data *data, int j);
void		render_up_enemy(t_data *data, int j);
void		render_down_enemy(t_data *data, int j);
int			render_enemy(t_data *data);
void		render_top(t_data *data);
void		render_right(t_data *data);
void		render_left(t_data *data);
void		render_down(t_data *data);
int			key_press(int keysym, t_data *data);
void		set_img(t_data *data);
void		print_img(t_data *data, void *img, int x, int y);
void		render_backgroud(t_data *data);
void		render_other2(t_data *data);
void		render_other(t_data *data);
int			render(t_data *data);
void		corerender(t_data *data);
int			chk_collect(t_data *data);
int			on_keypress(int keysym, t_data *data);
int			is_valid_matrix(char **matrix, struct s_hw couple);
int			heightofmatrix(char **map);
int			widthofmatrix(char **map);
int			validfilename(char *filename);
#endif