/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maryaada <maryaada@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 07:31:34 by maryaada          #+#    #+#             */
/*   Updated: 2026/12/04 15:46:22 by maryaada         ###   ########.fr       */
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
		test_ray(&g);
		print_game_info(&g);
	init_window(&g);
	load_textures(&g);
	printf("\n\n\n\n\nNO: %dx%d bpp=%d\n\n\n", g.tex[0].width, g.tex[0].height, g.tex[0].bpp);
	setup_hooks(&g);
	g.last_time = get_time();
	mlx_loop(g.mlx);
	free_game(&g);
	return (0);
}

void	print_game_info(t_game *g)
{
	int	y;

	printf("WE CAN USE PRINTF YAYAYAYAY\n");
	printf("NO:%s\nSO:%s\nWE:%s\nEA:%s\n",
		g->cfg.tex_path[0], g->cfg.tex_path[1],
		g->cfg.tex_path[2], g->cfg.tex_path[3]);
	printf("F:%06X C:%06X\n",
		g->cfg.floor_color, g->cfg.ceil_color);
	y = 0;
	while (g->map.grid[y])
		printf("|%s|\n", g->map.grid[y++]);
	printf("w=%d h=%d spawn=(%d,%d) %c\n",
		g->map.width, g->map.height,
		g->map.spawn_x, g->map.spawn_y,
		g->map.spawn_dir);
}
