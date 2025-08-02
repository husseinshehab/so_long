/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setimage.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 20:07:08 by hshehab           #+#    #+#             */
/*   Updated: 2024/07/23 18:27:02 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	set_img(t_data *data)
{
	data->width = widthoffile(data->map);
	data->height = heightofmatrix(data->map);
	data->img.floor = "walk.xpm";
	data->img.wall = "wall.xpm";
	data->img.player = "player.xpm";
	data->img.coin = "sowrd.xpm";
	data->img.enemy = "enemy.xpm";
	data->img.closeddoor = "closeddoor.xpm";
	data->img.opendoor = "opendoor.xpm";
	data->img.img_wall = mlx_xpm_file_to_image(data->mlx_ptr, data->img.wall,
			&(data->img.width), &(data->img.height));
	data->img.img_floor = mlx_xpm_file_to_image(data->mlx_ptr, data->img.floor,
			&(data->img.width), &(data->img.height));
	data->img.img_player = mlx_xpm_file_to_image(data->mlx_ptr,
			data->img.player, &(data->img.width), &(data->img.height));
	data->img.img_coin = mlx_xpm_file_to_image(data->mlx_ptr, data->img.coin,
			&(data->img.width), &(data->img.height));
	data->img.img_enemy = mlx_xpm_file_to_image(data->mlx_ptr, data->img.enemy,
			&(data->img.width), &(data->img.height));
	data->img.img_closeddoor = mlx_xpm_file_to_image(data->mlx_ptr,
			data->img.closeddoor, &(data->img.width), &(data->img.height));
	data->img.img_opendoor = mlx_xpm_file_to_image(data->mlx_ptr,
			data->img.opendoor, &(data->img.width), &(data->img.height));
}

void	print_img(t_data *data, void *img, int x, int y)
{
	mlx_put_image_to_window(data->mlx_ptr,
		data->mlx_win, img, data->img.width * x, data ->img.height * y);
}

void	render_backgroud(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (data->map[j] != NULL)
	{
		while (data->map[j][i] != '\0')
		{
			if (data->map[j][i] == data->content.wall)
				print_img(data, data->img.img_wall, i, j);
			if (data->map[j][i] == data->content.space)
				print_img(data, data->img.img_floor, i, j);
			else if (data->map[j][i] == data->content.exit)
			{
				if (!chk_collect(data))
					print_img(data, data->img.img_opendoor, i, j);
				else
					print_img(data, data->img.img_closeddoor, i, j);
			}
			i++;
		}
		i = 0;
		j++;
	}
}

void	render_other2(t_data *data)
{
	int	i;
	int	j;
	int	k;

	k = 0;
	i = 0;
	j = 0;
	while (data->map[j] != NULL)
	{
		while (data->map[j][i] != '\0')
		{
			if (data->map[j][i] == data->content.enemy)
			{
				data->pos.ex[k] = i ;
				data->pos.ey[k] = j ;
				print_img(data, data->img.img_enemy, i, j);
				k++;
			}
			i++;
		}
		i = 0;
		j++;
	}
}

void	render_other(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (data->map[j] != NULL)
	{
		while (data->map[j][i] != '\0')
		{
			if (data->map[j][i] == data->content.coin)
				print_img(data, data->img.img_coin, i, j);
			else if (data->map[j][i] == data->content.player)
			{
				data->pos.x = i ;
				data->pos.y = j;
				print_img(data, data->img.img_player, i, j);
			}
			i++;
		}
		i = 0;
		j++;
	}
}
