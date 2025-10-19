/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_draw_map3.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:54:16 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 18:45:18 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	my_pixel_put(t_img *img, int x, int y, int color)
{
	int	offset;

	if (x >= 0 && x < 1920 && y >= 0 && y < 1080)
	{
		offset = (img->line_len * y) + (x * (img->bits_per_pixel / 8));
		*((unsigned int *)(offset + img->data_address)) = color;
	}
}

void	slope_less_1(t_2int _2int, t_2pnts _2pnts, t_fdf *fdf, float dcolor)
{
	int	p;
	int	i;

	i = -1;
	p = 2 * abs(_2int.dy) - abs(_2int.dx);
	while (++i < abs(_2int.dx))
	{
		if (_2int.dx > 0)
			_2pnts.a.x += 1;
		else
			_2pnts.a.x -= 1;
		if (p < 0)
			p = p + 2 * abs(_2int.dy);
		else
		{
			if (_2int.dy > 0)
				_2pnts.a.y += 1;
			else
				_2pnts.a.y -= 1;
			p = p + 2 * abs(_2int.dy) - 2 * abs(_2int.dx);
		}
		my_pixel_put(fdf->img, _2pnts.a.x, _2pnts.a.y, _2pnts.a.color);
		_2pnts.a.color += dcolor;
	}
}

void	slope_bigger_1(t_2int _2int, t_2pnts _2pnts, t_fdf *fdf, float dcolor)
{
	int		p;
	int		i;

	i = -1;
	p = 2 * abs(_2int.dx) - abs(_2int.dy);
	while (++i < abs(_2int.dy))
	{
		if (_2int.dy > 0)
			_2pnts.a.y += 1;
		else
			_2pnts.a.y -= 1;
		if (p < 0)
			p = p + 2 * abs(_2int.dx);
		else
		{
			if (_2int.dx > 0)
				_2pnts.a.x += 1;
			else
				_2pnts.a.x -= 1;
			p = p + 2 * abs(_2int.dx) - 2 * abs(_2int.dy);
		}
		my_pixel_put(fdf->img, _2pnts.a.x, _2pnts.a.y, _2pnts.a.color);
		_2pnts.a.color += dcolor;
	}
}

void	draw_line(t_2d_pnt a, t_2d_pnt b, t_fdf *fdf)
{
	float	m;
	t_2int	_2int;
	float	dcolor;
	t_2pnts	_2pnts;

	_2pnts.a = a;
	_2pnts.b = b;
	_2int.dx = b.x - a.x;
	_2int.dy = b.y - a.y;
	dcolor = (float)(b.color - a.color) / _max(_2int.dx, _2int.dy);
	if (_2int.dx == 0)
	{
		slope_bigger_1(_2int, _2pnts, fdf, dcolor);
		return ;
	}
	m = _2int.dy / _2int.dx;
	if (fabsf(m) > 1)
		slope_bigger_1(_2int, _2pnts, fdf, dcolor);
	if (fabsf(m) < 1)
		slope_less_1(_2int, _2pnts, fdf, dcolor);
	if (fabsf(m) == 1)
		slope_bigger_1(_2int, _2pnts, fdf, dcolor);
}
