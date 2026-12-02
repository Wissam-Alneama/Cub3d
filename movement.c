/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: walneama <walneama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:15:11 by walneama          #+#    #+#             */
/*   Updated: 2026/12/02 12:42:24 by walneama         ###   ########.fr       */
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
	// HIT_MARGIN -> how close the player center may get to the wall
	return (is_wall(g, x + HIT_MARGIN, y + HIT_MARGIN)
		|| is_wall(g, x - HIT_MARGIN, y + HIT_MARGIN)
		|| is_wall(g, x + HIT_MARGIN, y - HIT_MARGIN)
		|| is_wall(g, x - HIT_MARGIN, y - HIT_MARGIN));
}

static void	try_move(t_game *g, double nx, double ny)
{
	if (!blocked(g, nx, g->player.y))
		g->player.x = nx;
	if (!blocked(g, g->player.x, ny))
		g->player.y = ny;
}

static void	move_player(t_game *g, double dt)
{
	double	mx;
	double	my;
	double	len;

	mx = 0;
	my = 0;
	if (g->keys.w)
		mx += g->player.dir_x;
	if (g->keys.w)
		my += g->player.dir_y;
	if (g->keys.s)
		mx -= g->player.dir_x;
	if (g->keys.s)
		my -= g->player.dir_y;
	if (g->keys.d)
		mx -= g->player.dir_y;
	if (g->keys.d)
		my += g->player.dir_x;
	if (g->keys.a)
		mx += g->player.dir_y;
	if (g->keys.a)
		my -= g->player.dir_x;
	len = sqrt(mx * mx + my * my);
	if (len == 0)
		return ;
	try_move(g, g->player.x + mx / len * MOVE_SPEED * dt,
		g->player.y + my / len * MOVE_SPEED * dt);
}

static void	rotate(t_player *p, double a)
{
	double	odx;
	double	opx;

	odx = p->dir_x;
	opx = p->plane_x;
	p->dir_x = p->dir_x * cos(a) - p->dir_y * sin(a);
	p->dir_y = odx * sin(a) + p->dir_y * cos(a);
	p->plane_x = p->plane_x * cos(a) - p->plane_y * sin(a);
	p->plane_y = opx * sin(a) + p->plane_y * cos(a);
}

void	update_player(t_game *g)
{
	double	dt;
	double	a;

	dt = frame_dt(g);
	move_player(g, dt);
	a = 0;
	if (g->keys.right)
		a += ROT_SPEED * dt;
	if (g->keys.left)
		a -= ROT_SPEED * dt;
	if (a != 0)
		rotate(&g->player, a);
}
