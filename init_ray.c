/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_ray.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maryaada <maryaada@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 20:05:45 by maryaada          #+#    #+#             */
/*   Updated: 2026/12/25 20:06:38 by maryaada         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

void	init_ray(t_game *g, t_ray *r, int x)
{
	double	view;

	view = 2.0 * x / WIN_W - 1;
	r->dir_x = g->player.dir_x + g->player.plane_x * view;
	r->dir_y = g->player.dir_y + g->player.plane_y * view;
	r->map_x = (int)g->player.x;
	r->map_y = (int)g->player.y;
	r->delta_x = 1e30;
	r->delta_y = 1e30;
	if (r->dir_x != 0)
		r->delta_x = fabs(1 / r->dir_x);
	if (r->dir_y != 0)
		r->delta_y = fabs(1 / r->dir_y);
}

void	init_step(t_game *g, t_ray *r)
{
	if (r->dir_x < 0)
	{
		r->step_x = -1;
		r->side_x = (g->player.x - r->map_x) * r->delta_x;
	}
	else
	{
		r->step_x = 1;
		r->side_x = (r->map_x + 1.0 - g->player.x) * r->delta_x;
	}
	if (r->dir_y < 0)
	{
		r->step_y = -1;
		r->side_y = (g->player.y - r->map_y) * r->delta_y;
	}
	else
	{
		r->step_y = 1;
		r->side_y = (r->map_y + 1.0 - g->player.y) * r->delta_y;
	}
}

void	run_dda(t_game *g, t_ray *r)
{
	while (g->map.grid[r->map_y][r->map_x] != '1')
	{
		if (r->side_x < r->side_y)
		{
			r->side_x += r->delta_x;
			r->map_x += r->step_x;
			r->side = 0;
		}
		else
		{
			r->side_y += r->delta_y;
			r->map_y += r->step_y;
			r->side = 1;
		}
	}
	if (r->side == 0)
		r->perp = r->side_x - r->delta_x;
	else
		r->perp = r->side_y - r->delta_y;
}
