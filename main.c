/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: walneama <walneama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 07:31:34 by maryaada          #+#    #+#             */
/*   Updated: 2026/12/25 17:38:34 by walneama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

int	main(int argc, char **argv)
{
	t_game	g;

	if (argc != 2)
	{
		write(2, "Error\nUsage: ./cub3D <map.cub>\n", 31);
		return (1);
	}
	ft_bzero(&g, sizeof(t_game));
	parse_file(&g, argv[1]);
	init_player(&g);
	init_window(&g);
	load_textures(&g);
	setup_hooks(&g);
	g.last_time = get_time();
	mlx_loop(g.mlx);
	free_game(&g);
	return (0);
}
