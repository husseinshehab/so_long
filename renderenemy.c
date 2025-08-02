/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   renderenemy.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 19:45:43 by hshehab           #+#    #+#             */
/*   Updated: 2024/07/15 21:03:38 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	render_right_enemy(t_data *data, int j)
{
	int	pos_x;
	int	pos_y;

	pos_x = data->pos.ex[j];
	pos_y = data->pos.ey[j];
	if (pos_x < data->width - 1
		&& data->map[pos_y][pos_x + 1] != data->content.wall
		&& data->map[pos_y][pos_x + 1] != data->content.coin
		&& data->map[pos_y][pos_x + 1] != data->content.exit
		&& data->map[pos_y][pos_x + 1] != data->content.enemy)
	{
		if (data->map[pos_y][pos_x + 1] == data->content.player)
		{
			ft_printf("you lose!");
			end(data);
		}
		data->map[pos_y][pos_x + 1] = data->content.enemy;
		data->map[pos_y][pos_x] = data->content.space;
		data->pos.ex[j] += data->img.height;
	}
}

void	render_left_enemy(t_data *data, int j)
{
	int	pos_x;
	int	pos_y;

	pos_x = data->pos.ex[j];
	pos_y = data->pos.ey[j];
	if (pos_x > 0 && data->map[pos_y][pos_x - 1] != data->content.wall
	&& data->map[pos_y][pos_x - 1] != data->content.coin
	&& data->map[pos_y][pos_x - 1] != data->content.exit
	&& data->map[pos_y][pos_x - 1] != data->content.enemy)
	{
		if (data->map[pos_y][pos_x - 1] == data->content.player)
		{
			ft_printf("you lose!");
			end(data);
		}
		data->map[pos_y][pos_x - 1] = data->content.enemy;
		data->map[pos_y][pos_x] = data->content.space;
		data->pos.ex[j] -= data->img.height;
	}
}

void	render_up_enemy(t_data *data, int j)
{
	int	pos_x;
	int	pos_y;

	pos_x = data->pos.ex[j];
	pos_y = data->pos.ey[j];
	if (pos_y > 0 && data->map[pos_y - 1][pos_x] != data->content.wall
		&& data->map[pos_y - 1][pos_x] != data->content.coin
		&& data->map[pos_y - 1][pos_x] != data->content.exit
		&& data->map[pos_y - 1][pos_x] != data->content.enemy)
	{
		if (data->map[pos_y - 1][pos_x] == data->content.player)
		{
			ft_printf("you lose!");
			end(data);
		}
		data->map[pos_y - 1][pos_x] = data->content.enemy;
		data->map[pos_y][pos_x] = data->content.space;
		data->pos.ey[j] -= data->img.width;
	}
}

void	render_down_enemy(t_data *data, int j)
{
	int	pos_x;
	int	pos_y;

	pos_x = data->pos.ex[j];
	pos_y = data->pos.ey[j];
	if (pos_y < data->height - 1
		&& data->map[pos_y + 1][pos_x] != data->content.wall
	&& data->map[pos_y + 1][pos_x] != data->content.coin
	&& data->map[pos_y + 1][pos_x] != data->content.exit
	&& data->map[pos_y + 1][pos_x] != data->content.enemy)
	{
		if (data->map[pos_y + 1][pos_x] == data->content.player)
		{
			ft_printf("you lose!");
			end(data);
		}
		data->map[pos_y + 1][pos_x] = data->content.enemy;
		data->map[pos_y][pos_x] = data->content.space;
		data->pos.ey[j] += data->img.width;
	}
}

int	render_enemy(t_data *data)
{
	uint64_t	c_time;
	int			j;
	int			i;

	c_time = gettime1();
	j = 0;
	if (c_time - data->pos.time >= 500)
	{
		while (j < 5)
		{
			data->pos.time = gettime1();
			i = rand() % 4;
			if (i == 0)
				render_left_enemy(data, j);
			else if (i == 1)
				render_right_enemy(data, j);
			else if (i == 2)
				render_up_enemy(data, j);
			else if (i == 3)
				render_down_enemy(data, j);
			j++;
		}
	}
	return (0);
}
