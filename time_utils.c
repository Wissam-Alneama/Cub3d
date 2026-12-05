/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maryaada <maryaada@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:01:16 by walneama          #+#    #+#             */
/*   Updated: 2026/12/05 15:54:13 by maryaada         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cubed.h"

double	get_time(void) //time in sec
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec + tv.tv_usec / 1000000.0);
}

double	frame_dt(t_game *g) // secs since prev frame
{
	double	now;
	double	dt;

	now = get_time();
	dt = now - g->last_time;
	g->last_time = now;
	if (dt > 0.1) //dt clamping
		dt = 0.1;
	return (dt);
}
