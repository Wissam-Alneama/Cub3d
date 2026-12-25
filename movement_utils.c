/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: walneama <walneama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 17:45:23 by walneama          #+#    #+#             */
/*   Updated: 2026/12/25 17:47:06 by walneama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

static int	is_wall(t_game *g, double x, double y)
{
	int	mx;
	int	my;

	mx = (int)x;
	my = (int)y;
	if (x < 0 || y < 0 || mx >= g->map.width || my >= g->map.height)
		return (1);
	return (g->map.grid[my][mx] != '0');
}

static int	blocked(t_game *g, double x, double y)
{
	return (is_wall(g, x + HIT_MARGIN, y + HIT_MARGIN)
		|| is_wall(g, x - HIT_MARGIN, y + HIT_MARGIN)
		|| is_wall(g, x + HIT_MARGIN, y - HIT_MARGIN)
		|| is_wall(g, x - HIT_MARGIN, y - HIT_MARGIN));
}

void	try_move(t_game *g, double nx, double ny)
{
	if (!blocked(g, nx, g->player.y))
		g->player.x = nx;
	if (!blocked(g, g->player.x, ny))
		g->player.y = ny;
}
