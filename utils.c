/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshehab <hshehab@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 20:15:53 by hshehab           #+#    #+#             */
/*   Updated: 2024/07/23 18:40:33 by hshehab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	render(t_data *data)
{
	render_backgroud(data);
	render_other(data);
	render_other2(data);
	render_enemy(data);
	return (0);
}

void	corerender(t_data *data)
{
	data->mlx_win = mlx_new_window(data->mlx_ptr,
			(data->width * data->img.width),
			(data->height * data->img.height), "so_long");
	if (data->mlx_ptr == NULL)
	{
		free(data->mlx_ptr);
		return ;
	}
	mlx_loop_hook(data->mlx_ptr, &render, data);
	mlx_hook(data->mlx_win, KeyPress, KeyPressMask, &key_press, data);
	mlx_hook(data->mlx_win, 17, 0, &end, data);
	mlx_loop(data->mlx_ptr);
	end(data);
}

int	chk_collect(t_data *data)
{
	int		i;
	int		y;
	int		count;

	i = 0;
	y = 0;
	count = 0;
	while (data->map[y])
	{
		while (data->map[y][i])
		{
			if (data->map[y][i] == data->content.coin)
				count++;
			i++;
		}
		i = 0;
		y++;
	}
	return (count);
}

int	on_keypress(int keysym, t_data *data)
{
	(void)data;
	ft_printf("key pressed : %d \n", keysym);
	if (keysym == 65307)
		on_destroy(data);
	return (0);
}

int	is_valid_matrix(char **matrix, struct s_hw couple)
{
	if (rectmatrix(matrix)
		&& checkboarders(matrix, couple.height, couple.width)
		&& containschars(matrix)
		&& validchars(matrix, couple.height, couple.width)
		&& validpathcp(matrix, couple)
		&& validpathep(matrix, couple))
		return (1);
	else
		return (0);
}
