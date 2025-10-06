/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ifadhli <ifadhli@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 02:13:38 by ifadhli           #+#    #+#             */
/*   Updated: 2025/04/15 00:25:55 by ifadhli          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <fcntl.h>
#include <stdlib.h>

int	count_line(int fd)
{
	char	*line;
	int		size;

	size = 0;
	line = get_next_line(fd);
	while (line)
	{
		free(line);
		size++;
		line = get_next_line(fd);
	}
	return (size);
}

void	allocate_map(t_data *data, int size)
{
	data->map = malloc(sizeof(char *) * (size + 1));
	if (!data->map)
	{
		perror("erreur d'allocation memoire");
		free(data);
		exit(1);
	}
}

int	check_map_ok(t_data *data)
{
	if (!is_square(data))
	{
		ft_printf("Erreur : map non carree\n");
		free_map(data->map);
		return (1);
	}
	data->count = is_c(data->map);
	if (!is_p(data->map, data) || !first_col_1(data->map)
		|| !last_col_1(data->map) || !last_line_1(data)
		|| !first_line_1(data) || !data->count || !is_e(data->map))
		return (ft_printf("Erreur : map invalide\n"), free_map(data->map), 1);
	data->map_copy = copy_map(data);
	if (!data->map_copy)
		return (perror("Erreur copie map\n"), free_map(data->map),
			free(data), 1);
	flood_fill(data, data->x, data->y);
	check_flood(data);
	return (0);
}

int	ini_mlx(t_data *data)
{
	data->lignes = 0;
	while (data->map[data->lignes])
		data->lignes++;
	data->colonnes = ft_strlen(data->map[0]);
	data->mlx = mlx_init();
	if (!data->mlx)
		return (perror("Erreur init MLX"), exit_game(data));
	get_map_dimensions(data);
	data->win = mlx_new_window(data->mlx, data->colonnes * TILE_SIZE,
			data->lignes * TILE_SIZE, "So Long");
	if (!data->win)
		return (perror("Erreur fenêtre"), clean_exit(data));
	return (0);
}

#define ERR_USE "Usage : %s <map.ber>\n"

int	main(int ac, char **av)
{
	static t_data	data = {0};
	int				size;
	int				i;

	size = 0;
	i = 0;
	if (ac != 2)
		return (ft_printf(ERR_USE, av[0]), 1);
	if (load_map(av[1], &data))
		return (1);
	if (check_map_ok(&data))
		return (1);
	if (ini_mlx(&data))
		return (1);
	lets_play(&data);
	get_next_line(-1);
	exit_game(&data);
	return (0);
}
