/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_draw_map4.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:54:21 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/30 12:49:58 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

static void	translate_2d_pnt_(t_2d_pnt *pnt, t_2d_vec vec)
{
	(*pnt).x = (*pnt).x + vec.x;
	(*pnt).y = (*pnt).y + vec.y;
}

static t_2d_pnt	isometric_prj_(t_3d_pnt pnt3d)
{
	t_2d_pnt	res;

	res.x = pnt3d.x * cos(0.4) - pnt3d.y * sin(0.4);
	res.y = pnt3d.x * 0.42651 + pnt3d.y * 0.73576 - pnt3d.z * sin(0.95);
	res.color = pnt3d.color;
	return (res);
}

t_2d_pnt	project_(t_3d_pnt pnt_3d, t_fdf *fdf)
{
	t_2d_pnt	res;
	t_2d_vec	vec;

	res = isometric_prj_(pnt_3d);
	vec.x = 1920 / 2 + fdf->camera->x_translation;
	vec.y = 1080 / 2 + fdf->camera->y_translation;
	translate_2d_pnt_(&res, vec);
	return (res);
}

t_3d_pnt	zoom_(t_3d_pnt pnt_3d, t_camera *camera)
{
	t_3d_pnt	res;

	res.x = pnt_3d.x * camera->zoom;
	res.y = pnt_3d.y * camera->zoom;
	res.z = pnt_3d.z * camera->flaterning;
	return (res);
}
