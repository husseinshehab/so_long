/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/23 18:40:10 by hshehab           #+#    #+#             */
/*   Updated: 2024/07/23 19:13:58 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	widthofmatrix(char **map)
{
	int	i;

	i = 0;
	if (map == NULL)
		return (0);
	while (map[0][i] != '\0')
	{
		i++;
	}
	return (i);
}

int	heightofmatrix(char **map)
{
	int	i;

	i = 0;
	if (map == NULL)
		return (0);
	while (map[i] != NULL)
		i++;
	return (i);
}

int	validfilename(char *filename)
{
	int	len;

	len = ft_strlen1(filename);
	if (len < 4 || filename[len -4] != '.' || filename[len -3] != 'b'
		|| filename[len -2] != 'e' || filename[len -1] != 'r')
		return (0);
	return (1);
}

int	end(t_data *data)
{
	int		i;

	i = 0;
	if (data->map != NULL)
	{
		while (data->map[i] != NULL)
		{
			free(data->map[i]);
			i++;
		}
		free(data->map);
		mlx_destroy_image(data->mlx_ptr, data->img.img_wall);
		mlx_destroy_image(data->mlx_ptr, data->img.img_floor);
		mlx_destroy_image(data->mlx_ptr, data->img.img_coin);
		mlx_destroy_image(data->mlx_ptr, data->img.img_player);
		mlx_destroy_image(data->mlx_ptr, data->img.img_closeddoor);
		mlx_destroy_image(data->mlx_ptr, data->img.img_opendoor);
		mlx_destroy_image(data->mlx_ptr, data->img.img_enemy);
		mlx_destroy_window(data->mlx_ptr, data->mlx_win);
	}
	mlx_destroy_display(data->mlx_ptr);
	free(data->mlx_ptr);
	exit(0);
}
