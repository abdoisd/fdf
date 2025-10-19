/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_control_management_bonus.c                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 14:07:58 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/26 14:28:55 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../sources/fdf.h"

void	black_image_(t_fdf *fdf)
{
	int	i;
	int	j;

	i = 0;
	while (i < 1080)
	{
		j = 0;
		while (j < 1920)
		{
			my_pixel_put(fdf->img, j, i, 0);
			j++;
		}
		i++;
	}
}

static int	key_press1(int key, t_fdf *fdf)
{
	if (key == 53)
		exit(0);
	if (key == 6)
		fdf->camera->gamma -= 0.05;
	if (key == 7)
		fdf->camera->alpha += 0.05;
	if (key == 16)
		fdf->camera->beta += 0.05;
	if (key == 69)
	{
		fdf->camera->zoom += 1;
		if (fdf->camera->zoom > fdf->camera->zoom_init_value * 2)
			fdf->camera->zoom = fdf->camera->zoom_init_value * 2;
	}
	if (key == 78)
	{
		fdf->camera->zoom -= 1;
		if (fdf->camera->zoom < fdf->camera->zoom_init_value * 0.5)
			fdf->camera->zoom = fdf->camera->zoom_init_value * 0.5;
	}
	return (0);
}

static int	key_press2(int key, t_fdf *fdf)
{
	if (key == 126)
		fdf->camera->y_translation -= 5;
	if (key == 124)
		fdf->camera->x_translation += 5;
	if (key == 123)
		fdf->camera->x_translation -= 5;
	if (key == 125)
		fdf->camera->y_translation += 5;
	if (key == 3)
	{
		fdf->camera->flaterning += 0.5;
		if (fdf->camera->flaterning > 15)
			fdf->camera->flaterning = 15;
	}
	return (0);
}

static int	key_press(int key, void *param)
{
	t_fdf	*fdf;

	fdf = (t_fdf *)param;
	if (fdf == NULL)
		return (0);
	key_press1(key, fdf);
	key_press2(key, fdf);
	black_image_(fdf);
	draw_map_(fdf->map, fdf);
	return (0);
}

void	control_management_(t_fdf *fdf)
{
	mlx_hook(fdf->win, 2, 0, key_press, fdf);
	mlx_hook(fdf->win, 17, 0, close_, fdf);
}
