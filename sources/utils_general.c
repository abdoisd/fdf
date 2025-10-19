/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_general.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:54:26 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 17:26:39 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	exit_f_(char *message)
{
	if (errno == 0)
		_put_str_endl(message, 2);
	else
		perror(message);
	exit(EXIT_FAILURE);
}
