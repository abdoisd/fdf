/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_init_fdf.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:54:29 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/26 15:37:47 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

t_fdf	*init_fdf_(void)
{
	t_fdf	*fdf;

	fdf = malloc(sizeof(t_fdf));
	if (fdf == NULL)
		exit_f_("malloc fdf");
	fdf->mlx = mlx_init();
	if (fdf->mlx == NULL)
		exit_f_("mlx_init failed");
	fdf->win = mlx_new_window(fdf->mlx, 1920, 1080, "The magic of fdf");
	if (fdf->win == NULL)
		exit_f_("mlx_new_window failed");
	fdf->img = malloc(sizeof(t_img));
	if (fdf->img == NULL)
		exit_f_("malloc fdf->img failed");
	fdf->img->img_ptr = mlx_new_image(fdf->mlx, 1920, 1080);
	if (fdf->img == NULL)
		exit_f_("mlx_new_image failed");
	fdf->img->data_address = mlx_get_data_addr(
			fdf->img->img_ptr,
			&fdf->img->bits_per_pixel,
			&fdf->img->line_len,
			&fdf->img->endian);
	if (fdf->img->data_address == NULL)
		exit_f_("mlx_get_data_addr failed");
	return (fdf);
}

t_camera	*init_camera_(t_fdf *fdf)
{
	t_camera	*camera;

	camera = malloc(sizeof(t_camera));
	if (camera == NULL)
		exit_f_("init_camera_ failed");
	camera->gamma = 0;
	camera->alpha = 0;
	camera->beta = 0;
	camera->flaterning = 4;
	camera->zoom_init_value = _min(
			((1920 / 2) / fdf->map->width),
			((1080 / 2) / fdf->map->height)
			);
	camera->zoom = camera->zoom_init_value;
	camera->x_translation = 0;
	camera->y_translation = 0;
	return (camera);
}
