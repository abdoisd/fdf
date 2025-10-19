/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_3d_adjustments.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:53:59 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 15:29:03 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"
#include <stdio.h>

void	translate_3d_(t_map *map, t_3d_pnt **values, t_3d_vec vec)
{
	int	x;
	int	y;

	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->width)
		{
			values[y][x].x += vec.x;
			values[y][x].y += vec.y;
			values[y][x].z += vec.z;
			x++;
		}
		y++;
	}
}

void	scale_3d_(t_map *map, t_3d_pnt **values, int scalar)
{
	int	x;
	int	y;

	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->width)
		{
			values[y][x].x *= scalar;
			values[y][x].y *= scalar;
			values[y][x].z *= scalar;
			x++;
		}
		y++;
	}
}

int	map_heighest_altitude(t_map *map)
{
	int	x;
	int	y;
	int	max;

	max = -2147483648;
	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->width)
		{
			if (map->values[y][x].z > max)
				max = map->values[y][x].z;
			x++;
		}
		y++;
	}
	return (max);
}

void	init_3d_adjustments_(t_map *map)
{
	t_3d_vec	vec;

	vec.x = -(map->width / 2);
	vec.y = -(map->height / 2);
	vec.z = -(map_heighest_altitude(map) / 2);
	translate_3d_(map, map->values, vec);
}
