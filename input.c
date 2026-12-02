/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: walneama <walneama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:38:47 by walneama          #+#    #+#             */
/*   Updated: 2026/12/02 11:55:50 by walneama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

static void	set_key(t_game *g, int key, int val)
{
	if (key == KEY_W)
		g->keys.w = val;
	else if (key == KEY_S)
		g->keys.s = val;
	else if (key == KEY_A)
		g->keys.a = val;
	else if (key == KEY_D)
		g->keys.d = val;
	else if (key == KEY_LEFT)
		g->keys.left = val;
	else if (key == KEY_RIGHT)
		g->keys.right = val;
}

int	key_press(int key, t_game *g)
{
	if (key == KEY_ESC)
		mlx_loop_end(g->mlx);
	set_key(g, key, 1);
	return (0);
}

int	key_release(int key, t_game *g)
{
	set_key(g, key, 0);
	return (0);
}

int	focus_out(t_game *g)
{
	ft_bzero(&g->keys, sizeof(t_keys));
	return (0);
}
