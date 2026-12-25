/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maryaada <maryaada@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 17:49:54 by walneama          #+#    #+#             */
/*   Updated: 2026/12/25 20:13:21 by maryaada         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

static void	draw_span(t_game *g, int x, int from, int to, int color)
{
	while (from < to)
	{
		put_pixel(&g->frame, x, from, color);
		from++;
	}
}

static void	draw_column(t_game *g, t_ray *r, int x)
{
	if (r->perp < 0.05)
		r->perp = 0.05;
	r->line_h = (int)(WIN_H / r->perp);
	r->start = WIN_H / 2 - r->line_h / 2;
	r->end = WIN_H / 2 + r->line_h / 2;
	if (r->start < 0)
		r->start = 0;
	if (r->end > WIN_H)
		r->end = WIN_H;
	set_tex_x(g, r);
	draw_span(g, x, 0, r->start, g->cfg.ceil_color);
	draw_wall(g, r, x);
	draw_span(g, x, r->end, WIN_H, g->cfg.floor_color);
}

void	cast_rays(t_game *g)
{
	t_ray	r;
	int		x;

	x = 0;
	while (x < WIN_W)
	{
		init_ray(g, &r, x);
		init_step(g, &r);
		run_dda(g, &r);
		draw_column(g, &r, x);
		x++;
	}
}
