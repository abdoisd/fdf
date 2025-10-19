/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:53:55 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 14:53:55 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include "../libft/libft.h"
# include "../get_next_line_lib/get_next_line.h"

# include "../minilibx-linux/mlx.h"
# include <errno.h>
# include <stdio.h>
# include <math.h>

typedef struct s_2d_pnt
{
	int	x;
	int	y;
	int	color;
}				t_2d_pnt;

typedef t_2d_pnt	t_2d_vec;

typedef struct s_3d_pnt
{
	int	x;
	int	y;
	int	z;
	int	color;
}				t_3d_pnt;

typedef t_3d_pnt	t_3d_vec;

typedef struct s_img
{
	void	*img_ptr;
	char	*data_address;
	int		bits_per_pixel;
	int		line_len;
	int		endian;
}				t_img;

typedef struct s_camera
{
	float	zoom_init_value;
	float	zoom;
	double	beta;
	double	gamma;
	double	alpha;
	float	flaterning;
	float	x_translation;
	float	y_translation;
}				t_camera;

typedef struct s_map
{
	t_3d_pnt	**values;
	int			height;
	int			width;
}				t_map;

typedef struct s_fdf
{
	void		*mlx;
	void		*win;
	t_img		*img;
	t_camera	*camera;
	t_map		*map;
}				t_fdf;

// ======== Checking the args ========
void		check_args_(int nbr_args, char **v);

// ======== Init fdf ========
t_fdf		*init_fdf_(void);
t_camera	*init_camera_(t_fdf *fdf);

// ======== parsing the map ========
t_map		*parse_map_(char *path_to_map);

// ======== drawing the map ========
void		draw_map_(t_map	*map, t_fdf *fdf);

// ======== General purpose ========
int			close_(void *param);
void		exit_f_(char *message);
void		black_image_(t_fdf *fdf);
int			map_heighest_altitude(t_map *map);

// ======== 3d adjustments ========
void		init_3d_adjustments_(t_map *map);
t_3d_pnt	**adjust_(t_map *map, t_fdf *fdf);
void		draw_line(t_2d_pnt a, t_2d_pnt b, t_fdf *fdf);
t_2d_pnt	project_(t_3d_pnt pnt_3d, t_fdf *fdf);
void		my_pixel_put(t_img *img, int x, int y, int color);
void		control_management_(t_fdf *fdf);
t_3d_pnt	zoom_(t_3d_pnt pnt_3d, t_camera *camera);

// ======== Helper structs ========
typedef struct s_2int
{
	int	dx;
	int	dy;
}				t_2int;

typedef struct s_2pnts
{
	t_2d_pnt	a;
	t_2d_pnt	b;
}				t_2pnts;

#endif
