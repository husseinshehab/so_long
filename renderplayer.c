/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   renderplayer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 19:59:58 by hshehab           #+#    #+#             */
/*   Updated: 2024/07/22 19:49:51 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	render_top(t_data *data)
{
	int	pos_x;
	int	pos_y;

	pos_x = data->pos.x ;
	pos_y = data->pos.y;
	if (data->map[pos_y - 1][pos_x] != data->content.wall)
	{
		if (data->map[pos_y - 1][pos_x] != data->content.exit)
		{
			if (data->map[pos_y - 1][pos_x] == data->content.enemy)
				end(data);
			data->map[pos_y - 1][pos_x] = data->content.player;
			data->map[pos_y][pos_x] = data->content.space;
			data->count += 1;
			ft_printf("count: %d\n", data->count);
		}
		else
		{
			if (chk_collect(data) == 0)
				end(data);
		}
	}
}

void	render_right(t_data *data)
{
	int	pos_x;
	int	pos_y;

	pos_x = data->pos.x;
	pos_y = data->pos.y ;
	if (data->map[pos_y][pos_x + 1] != data->content.wall)
	{
		if (data->map[pos_y][pos_x + 1] != data->content.exit)
		{
			if (data->map[pos_y][pos_x + 1] == data->content.enemy)
				end(data);
			data->map[pos_y][pos_x + 1] = data->content.player;
			data->map[pos_y][pos_x] = data->content.space;
			data->count += 1;
			ft_printf("count: %d\n", data->count);
		}
		else
		{
			if (chk_collect(data) == 0)
				end(data);
		}
	}
}

void	render_left(t_data *data)
{
	int	pos_x;
	int	pos_y;

	pos_x = data->pos.x ;
	pos_y = data->pos.y ;
	if (data->map[pos_y][pos_x - 1] != data->content.wall)
	{
		if (data->map[pos_y][pos_x - 1] != data->content.exit)
		{
			if (data->map[pos_y][pos_x -1] == data->content.enemy)
				end(data);
			data->map[pos_y][pos_x - 1] = data->content.player;
			data->map[pos_y][pos_x] = data->content.space;
			data->count += 1;
			ft_printf("count: %d\n", data->count);
		}
		else
		{
			if (chk_collect(data) == 0)
				end(data);
		}
	}
}

void	render_down(t_data *data)
{
	int	pos_x;
	int	pos_y;

	pos_x = data->pos.x;
	pos_y = data->pos.y ;
	if (data->map[pos_y + 1][pos_x] != data->content.wall)
	{
		if (data->map[pos_y + 1][pos_x] != data->content.exit)
		{
			if (data->map[pos_y + 1][pos_x] == data->content.enemy)
				end(data);
			data->map[pos_y + 1][pos_x] = data->content.player;
			data->map[pos_y][pos_x] = data->content.space;
			data->count += 1;
			ft_printf("count: %d\n", data->count);
		}
		else
		{
			if (chk_collect(data) == 0)
				end(data);
		}
	}
}

int	key_press(int keysym, t_data *data)
{
	if (keysym == 65307)
		end(data);
	else if (keysym == 119)
		render_top(data);
	else if (keysym == 100)
		render_right(data);
	else if (keysym == 97)
		render_left(data);
	else if (keysym == 115)
		render_down(data);
	return (0);
}
