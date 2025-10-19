/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_draw_map2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:54:12 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/26 15:04:08 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

static t_3d_pnt	rotate_arround_z(t_3d_pnt pnt3d, double gamma)
{
	t_3d_pnt	res;

	res.x = pnt3d.x * cos(gamma) - pnt3d.y * sin(gamma);
	res.y = pnt3d.x * sin(gamma) + pnt3d.y * cos(gamma);
	res.z = pnt3d.z;
	return (res);
}

static t_3d_pnt	rotate_arround_x(t_3d_pnt pnt3d, double alpha)
{
	t_3d_pnt	res;

	res.x = pnt3d.x;
	res.y = pnt3d.y * cos(alpha) - pnt3d.z * sin(alpha);
	res.z = pnt3d.y * sin(alpha) + pnt3d.z * cos(alpha);
	return (res);
}

static t_3d_pnt	rotate_arround_y(t_3d_pnt pnt3d, double beta)
{
	t_3d_pnt	res;

	res.z = pnt3d.z * cos(beta) - pnt3d.x * sin(beta);
	res.y = pnt3d.y;
	res.x = pnt3d.z * sin(beta) + pnt3d.x * cos(beta);
	return (res);
}

t_3d_pnt	rotations_(t_3d_pnt values_x_y, t_fdf *fdf)
{
	t_3d_pnt	res;

	res = values_x_y;
	res = rotate_arround_z(res, fdf->camera->gamma);
	res = rotate_arround_x(res, fdf->camera->alpha);
	res = rotate_arround_y(res, fdf->camera->beta);
	return (res);
}

t_3d_pnt	**adjust_(t_map *map, t_fdf *fdf)
{
	int			x;
	int			y;
	t_3d_pnt	**values;

	values = malloc(sizeof(t_3d_pnt *) * map->height);
	if (values == NULL)
		exit_f_("malloc values in adjust_ failed");
	y = 0;
	while (y < map->height)
	{
		values[y] = malloc(sizeof(t_3d_pnt) * (map->width));
		if (values[y] == NULL)
			exit_f_("malloc values[y] in adjust failed");
		x = 0;
		while (x < map->width)
		{
			values[y][x] = map->values[y][x];
			values[y][x] = zoom_(values[y][x], fdf->camera);
			values[y][x] = rotations_(values[y][x], fdf);
			values[y][x].color = map->values[y][x].color;
			x++;
		}
		y++;
	}
	return (values);
}
