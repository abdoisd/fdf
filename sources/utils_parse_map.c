/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_parse_map.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:54:33 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 14:54:33 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

t_3d_pnt	get_each_line_h_(char *alt_color, t_3d_pnt	res)
{
	char	**split_res;

	if (alt_color == NULL)
		exit_f_("get_each_line_h failed");
	if (_char_is_in_str(',', alt_color))
	{
		split_res = _split(alt_color, ",");
		if (split_res == NULL)
			exit_f_("_split in get_each_line_h_ failed");
		res.z = _stoi(split_res[0]);
		res.color = _stoi_base(split_res[1] + 2, "0123456789abcdef");
		free(split_res[0]);
		free(split_res[1]);
		free(split_res);
	}
	else
	{
		res.z = _stoi(alt_color);
		if (res.z != 0)
			res.color = 0xff00ff;
		else
			res.color = 0xffffff;
	}
	return (res);
}

t_3d_pnt	*get_each_line_(char *line, t_map *map, int y)
{
	char		**split_res;
	int			x;
	t_3d_pnt	*res;
	int			nbr_pts_in_line;

	split_res = _split(line, " \n");
	if (split_res == NULL || map == NULL)
		exit_f_("get_each_line_ failed");
	nbr_pts_in_line = 0;
	while (split_res[nbr_pts_in_line])
		nbr_pts_in_line++;
	map->width = nbr_pts_in_line;
	res = malloc(sizeof(t_3d_pnt) * (map->width));
	if (res == NULL)
		exit_f_("malloc each line in map failed");
	x = 0;
	while (split_res[x])
	{
		res[x].x = x;
		res[x].y = y;
		res[x] = get_each_line_h_(split_res[x], res[x]);
		free(split_res[x++]);
	}
	free(split_res);
	return (res);
}

int	nbr_lines_in_map(char *path_to_map, int fd_, t_map *map)
{
	int		fd;
	char	*line;
	int		nbr_lines;

	fd = open(path_to_map, O_RDONLY);
	if (fd == -1)
	{
		free(map);
		close(fd_);
		exit_f_("open");
	}
	nbr_lines = 0;
	line = get_next_line(fd);
	while (line)
	{
		nbr_lines++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (nbr_lines);
}

t_map	*parse_map_h_(int *fd, char *path_to_map)
{
	t_map	*map;

	if (path_to_map == NULL)
		exit_f_("parse_map_ failed");
	map = malloc(sizeof(t_map));
	if (map == NULL)
		exit_f_("malloc t_map *map");
	*fd = open(path_to_map, O_RDONLY);
	if (*fd == -1)
	{
		free(map);
		exit_f_("open");
	}
	return (map);
}

t_map	*parse_map_(char *path_to_map)
{
	int		fd;
	char	*line;
	int		y;
	t_map	*map;

	map = parse_map_h_(&fd, path_to_map);
	map->height = nbr_lines_in_map(path_to_map, fd, map);
	map->values = malloc(sizeof(t_3d_pnt *) * map->height);
	if (map->values == NULL)
	{
		close(fd);
		free(map);
		exit_f_("malloc lines in map failed");
	}
	line = get_next_line(fd);
	y = 0;
	while (line)
	{
		map->values[y] = get_each_line_(line, map, y);
		free(line);
		line = get_next_line(fd);
		y++;
	}
	close(fd);
	return (map);
}
