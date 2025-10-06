/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_p.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ifadhli <ifadhli@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 00:35:09 by ifadhli           #+#    #+#             */
/*   Updated: 2025/04/14 23:57:16 by ifadhli          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	is_p(char **str, t_data *data)
{
	int	i;
	int	j;
	int	count;

	i = 0;
	count = 0;
	if (!str)
		return (ft_printf("Erreur : La map est introuvable ou vide.\n"), 0);
	while (str[i])
	{
		j = 0;
		while (str[i][j++])
		{
			if (str[i][j] == 'P')
			{
				count += 1;
				data->x = i;
				data->y = j;
			}
		}
		i++;
	}
	if (count != 1)
		return (ft_printf("Erreur : Nbr de joueurs incorrect (%d)\n", count), 0);
	return (1);
}
