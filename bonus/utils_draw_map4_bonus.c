/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_draw_map4_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 14:10:24 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/26 16:29:05 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../sources/fdf.h"

static void	translate_2d_pnt_(t_2d_pnt *pnt, t_2d_vec vec)
{
	(*pnt).x = (*pnt).x + vec.x;
	(*pnt).y = (*pnt).y + vec.y;
}

static t_2d_pnt	parallel_prj_(t_3d_pnt pnt_3d)
{
	t_2d_pnt	pnt_2d;

	pnt_2d.x = pnt_3d.x;
	pnt_2d.y = pnt_3d.y;
	pnt_2d.color = pnt_3d.color;
	return (pnt_2d);
}

t_2d_pnt	project_(t_3d_pnt pnt_3d, t_fdf *fdf)
{
	t_2d_pnt	res;
	t_2d_vec	vec;

	res = parallel_prj_(pnt_3d);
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
