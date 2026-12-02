/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_window.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: walneama <walneama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 19:46:04 by maryaada          #+#    #+#             */
/*   Updated: 2026/12/02 11:59:41 by walneama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

static int	close_game(t_game *g)
{
	mlx_loop_end(g->mlx);
	return (0);
}

void	setup_hooks(t_game *g)
{
	mlx_hook(g->win, 17, 1L << 17, close_game, g);
	mlx_hook(g->win, 2, 1L << 0, key_press, g);
	mlx_hook(g->win, 3, 1L << 1, key_release, g);
	mlx_hook(g->win, 10, 1L << 21, focus_out, g);
	mlx_hook(g->win, 12, 1L << 15, game_loop, g);
	mlx_loop_hook(g->mlx, game_loop, g);
}
