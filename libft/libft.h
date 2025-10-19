/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:54:53 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 14:54:53 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <unistd.h>
# include <stdlib.h>

int			_str_len(char *str);
void		_put_str(char *str, int fd);
void		_put_str_endl(char *str, int fd);
int			_char_is_in_str(char c, char *str);

char		**_split(char *str, char *set);
int			_is_digit(char c);
long long	_stoi(char *str);
void		_bzero(void *s, size_t n);

// =========== math ===========
int			_min(int nbr1, int nbr2);
int			_max(int a, int b);

int			_stoi_base(char *str, char *base);

#endif
