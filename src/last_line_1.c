/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   last_line_1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ifadhli <ifadhli@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 00:25:53 by ifadhli           #+#    #+#             */
/*   Updated: 2025/04/15 00:02:51 by ifadhli          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	last_line_1(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (data->map[i])
		i++;
	i--;
	while (data->map[i][j] != '\n')
	{
		if (data->map[i][j] != '1')
			return (0);
		j++;
	}
	return (1);
}
