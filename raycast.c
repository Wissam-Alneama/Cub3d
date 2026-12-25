/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: walneama <walneama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 17:49:54 by walneama          #+#    #+#             */
/*   Updated: 2026/12/25 22:12:09 by walneama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

static void	draw_span(t_game *g, t_span *s)
{
	while (s->from < s->to)
	{
		put_pixel(&g->frame, s->x, s->from, s->color);
		s->from++;
	}
}

static void	draw_column(t_game *g, t_ray *r, int x)
{
	t_span	s;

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
	s.x = x;
	s.from = 0;
	s.to = r->start;
	s.color = g->cfg.ceil_color;
	draw_span(g, &s);
	draw_wall(g, r, x);
	s.from = r->end;
	s.to = WIN_H;
	s.color = g->cfg.floor_color;
	draw_span(g, &s);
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
