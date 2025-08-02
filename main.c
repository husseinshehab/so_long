/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/14 13:49:55 by hshehab           #+#    #+#             */
/*   Updated: 2024/07/23 18:41:34 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

uint64_t	gettime1(void)
{
	struct timeval	tv;

	gettimeofday(&tv, 0);
	return (tv.tv_sec * (uint64_t) 1000 + (tv.tv_usec / 1000));
}

void	setcontent(t_data *data)
{
	data->content.exit = 'E';
	data->content.player = 'P';
	data->content.wall = '1';
	data->content.space = '0';
	data->content.coin = 'C';
	data->content.enemy = 'K';
	data->content.count_c = 0;
	data->content.count_e = 0;
	data->content.count_p = 0;
	data->pos.time = gettime1();
}

int	on_destroy(t_data *data)
{
	mlx_destroy_window(data->mlx_ptr, data->mlx_win);
	mlx_destroy_display(data->mlx_ptr);
	free(data->mlx_ptr);
	exit(0);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data		data;
	int			width;
	int			height;
	struct s_hw	couple;

	data.count = 0;
	data.mlx_ptr = mlx_init();
	data.map = maptomatrix(argv[argc -1]);
	width = widthofmatrix(data.map);
	height = heightofmatrix(data.map);
	couple.height = height;
	couple.width = width;
	setcontent(&(data));
	if (width < 3 || height < 3 || !is_valid_matrix(data.map, couple)
		|| !chk_collect(&data) || !validfilename(argv[argc - 1]))
	{
		free_char_matrix(data.map);
		mlx_destroy_display(data.mlx_ptr);
		free(data.mlx_ptr);
		return (0);
	}
	set_img(&data);
	corerender(&data);
	end(&data);
	return (0);
}
