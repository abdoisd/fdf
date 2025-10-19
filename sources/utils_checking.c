/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_checking.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:54:02 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 14:54:02 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	check_args_(int nbr_args, char **v)
{
	int	fd;

	if (nbr_args != 2)
		exit_f_("Usage: ./fdf <map.fdf>");
	fd = open(v[1], O_RDONLY);
	if (fd == -1)
		exit_f_("open");
	close(fd);
}
