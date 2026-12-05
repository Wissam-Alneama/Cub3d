/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maryaada <maryaada@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 15:27:56 by maryaada          #+#    #+#             */
/*   Updated: 2026/12/05 15:55:32 by maryaada         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

void	load_textures(t_game *g)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		g->tex[i].ptr = mlx_xpm_file_to_image(g->mlx, g->cfg.tex_path[i],
				&g->tex[i].width, &g->tex[i].height);
		if (!g->tex[i].ptr)
			error_exit(g, "Cannot load texture");
		g->tex[i].addr = mlx_get_data_addr(g->tex[i].ptr, &g->tex[i].bpp,
				&g->tex[i].line_len, &g->tex[i].endian);
		i++;
	}
}

int	get_pixel(t_img *img, int x, int y)
{
	char	*src;

	src = img->addr + y * img->line_len + x * (img->bpp / 8);
	return (*(unsigned int *)src);
}

void	set_tex_x(t_game *g, t_ray *r)
{
	t_img	*t;
	double	wall_x;

	t = &g->tex[tex_id(r)];
	if (r->side == 0)
		wall_x = g->player.y + r->perp * r->dir_y;
	else
		wall_x = g->player.x + r->perp * r->dir_x;
	wall_x -= floor(wall_x);
	r->tex_x = (int)(wall_x * t->width);
	if ((r->side == 0 && r->dir_x > 0) || (r->side == 1 && r->dir_y < 0))
		r->tex_x = t->width - r->tex_x - 1;
}

void	draw_wall(t_game *g, t_ray *r, int x)
{
	t_img	*t;
	double	step;
	double	pos;
	int		y;
	int		ty;

	t = &g->tex[tex_id(r)];
	step = (double)t->height / r->line_h;
	pos = (r->start - WIN_H / 2 + r->line_h / 2) * step;
	y = r->start;
	while (y < r->end)
	{
		ty = (int)pos;
		if (ty >= t->height)
			ty = t->height - 1;
		pos += step;
		put_pixel(&g->frame, x, y, get_pixel(t, r->tex_x, ty));
		y++;
	}
}

// int	tex_id(t_ray *r)
// {
// 	if (r->side == 0 && r->step_x > 0)
// 		return (ID_WE);
// 	if (r->side == 0)
// 		return (ID_EA);
// 	if (r->step_y > 0)
// 		return (ID_NO);
// 	return (ID_SO);
// }



int	tex_id(t_ray *r)
{
	if (r->side == 0 && r->dir_x > 0)
		return (ID_EA);
	if (r->side == 0)
		return (ID_WE);
	if (r->dir_y > 0)
		return (ID_SO);
	return (ID_NO);
}
