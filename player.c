/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: walneama <walneama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 17:47:28 by walneama          #+#    #+#             */
/*   Updated: 2026/12/25 17:48:07 by walneama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

static void	set_dir(t_player *p, double dx, double dy)
{
	p->dir_x = dx;
	p->dir_y = dy;
	p->plane_x = -dy * 0.66;
	p->plane_y = dx * 0.66;
}

void	init_player(t_game *g)
{
	t_player	*p;

	p = &g->player;
	p->x = g->map.spawn_x + 0.5;
	p->y = g->map.spawn_y + 0.5;
	if (g->map.spawn_dir == 'N')
		set_dir(p, 0, -1);
	else if (g->map.spawn_dir == 'S')
		set_dir(p, 0, 1);
	else if (g->map.spawn_dir == 'E')
		set_dir(p, 1, 0);
	else
		set_dir(p, -1, 0);
}
