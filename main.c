/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/26 13:26:51 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/26 13:26:51 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sources/fdf.h"

int	main(int argc, char **argv)
{
	t_fdf	*fdf;

	errno = 0;
	check_args_(argc, argv);
	fdf = init_fdf_();
	fdf->map = parse_map_(argv[1]);
	fdf->camera = init_camera_(fdf);
	init_3d_adjustments_(fdf->map);
	draw_map_(fdf->map, fdf);
	control_management_(fdf);
	mlx_loop(fdf->mlx);
	exit(EXIT_SUCCESS);
}
