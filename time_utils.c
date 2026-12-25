/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: walneama <walneama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:01:16 by walneama          #+#    #+#             */
/*   Updated: 2026/12/25 17:39:31 by walneama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

double	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec + tv.tv_usec / 1000000.0);
}

double	frame_dt(t_game *g)
{
	double	now;
	double	dt;

	now = get_time();
	dt = now - g->last_time;
	g->last_time = now;
	if (dt > 0.1)
		dt = 0.1;
	return (dt);
}
