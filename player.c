#include "cubed.h"

static void	set_dir(t_player *p, double dx, double dy)
{
	p->dir_x = dx;
	p->dir_y = dy;
	p->plane_x = -dy * 0.66; //this number controls the fov of the player view
	p->plane_y = dx * 0.66;
}

void	init_player(t_game *g)
{
	t_player *p;
	p = &g->player;
	p->x = g->map.spawn_x + 0.5;
	p->y = g->map.spawn_y + 0.5;
	printf("x and y for the player is:     (%.2f, %.2f) \n\n\n", p->x, p->y);
	if (g->map.spawn_dir == 'N')
		set_dir(p, 0, -1);
	else if (g->map.spawn_dir == 'S')
		set_dir(p, 0, 1);
	else if (g->map.spawn_dir == 'E')
		set_dir(p, 1, 0);
	else
		set_dir(p, -1, 0);

	printf("spawn=(%d,%d) %c\n", g->map.spawn_x, g->map.spawn_y, g->map.spawn_dir);
	printf("pos=(%.2f,%.2f) dir=(%.0f,%.0f) plane=(%.2f,%.2f)\n", p->x, p->y, p->dir_x, p->dir_y, p->plane_x, p->plane_y);
}


