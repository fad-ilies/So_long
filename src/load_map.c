/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ifadhli <ifadhli@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 00:24:31 by ifadhli           #+#    #+#             */
/*   Updated: 2025/04/15 00:25:16 by ifadhli          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	load_map(char *av, t_data *data)
{
	int		fd;
	int		size;
	int		i;
	char	*line;

	fd = open_fil(av);
	if (fd < 0)
		return (1);
	size = count_line(fd);
	close(fd);
	allocate_map(data, size);
	fd = open_fil(av);
	if (fd < 0)
		return (free_map(data->map), 1);
	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		data->map[i++] = line;
		line = get_next_line(fd);
	}
	data->map[i] = NULL;
	close(fd);
	return (0);
}
