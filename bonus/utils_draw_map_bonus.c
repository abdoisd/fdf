/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_draw_map_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 13:57:32 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/26 14:27:00 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../sources/fdf.h"

static void	draw_the_lines_(int x, int y, t_fdf *fdf, t_3d_pnt **values)
{
	if (x + 1 < fdf->map->width)
		draw_line(
			project_(values[y][x], fdf),
			project_(values[y][x + 1], fdf), fdf);
	if (y + 1 < fdf->map->height)
		draw_line(
			project_(values[y][x], fdf),
			project_(values[y + 1][x], fdf), fdf);
	if (x + 1 < fdf->map->width && y + 1 < fdf->map->height)
		draw_line(
			project_(values[y][x], fdf),
			project_(values[y + 1][x + 1], fdf), fdf);
	if (x - 1 >= 0 && y + 1 < fdf->map->height)
		draw_line(
			project_(values[y][x], fdf),
			project_(values[y + 1][x - 1], fdf), fdf);
}

void	draw_map_(t_map	*map, t_fdf *fdf)
{
	int			x;
	int			y;
	t_3d_pnt	**values;

	values = adjust_(map, fdf);
	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->width)
		{
			draw_the_lines_(x, y, fdf, values);
			x++;
		}
		free(values[y]);
		y++;
	}
	free(values);
	mlx_put_image_to_window(fdf->mlx, fdf->win, fdf->img->img_ptr, 0, 0);
}
