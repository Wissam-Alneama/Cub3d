/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cubed.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: walneama <walneama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 07:31:29 by maryaada          #+#    #+#             */
/*   Updated: 2026/12/25 22:11:25 by walneama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUBED_H
# define CUBED_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <sys/time.h>
# include <math.h>
# include "minilibx-linux/mlx.h" //miss me? 
# include <fcntl.h>
# include "libft.h"

# define WIN_W 600
# define WIN_H 600
# define KEY_ESC 65307

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define MOVE_SPEED 3.0
# define ROT_SPEED 2.0
# define HIT_MARGIN 0.2

typedef enum e_elem
{
	ID_NO,
	ID_SO,
	ID_WE,
	ID_EA,
	ID_F,
	ID_C,
	ID_COUNT
}	t_elem;

typedef struct s_config
{
	char	*tex_path[4];
	int		floor_color;
	int		ceil_color;
	int		seen[ID_COUNT];
}	t_config;

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
	int		spawn_x;
	int		spawn_y;
	char	spawn_dir;
}	t_map;

typedef struct s_player
{
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_ray
{
	double	dir_x;
	double	dir_y;
	double	delta_x;
	double	delta_y;
	double	side_x;
	double	side_y;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
	double	perp;
	double	wall_x;
	int		tex_x;
	int		line_h;
	int		start;
	int		end;
}	t_ray;

typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}	t_keys;

typedef struct s_game
{
	t_config	cfg;
	t_map		map;
	t_player	player;
	t_img		frame;
	t_img		tex[4];
	t_keys		keys;
	double		last_time;
	char		**lines;
	void		*mlx;
	void		*win;
}	t_game;

typedef struct s_span
{
	int	x;
	int	from;
	int	to;
	int	color;
}	t_span;

// error checking
void	free_tab(char **tab);
void	free_game(t_game *g);
void	error_exit(t_game *g, char *msg);

// parsing
void	parse_file(t_game *g, char *path);
void	parse_element(t_game *g, char *line);
void	parse_color(t_game *g, int id, char *s);
void	parse_map(t_game *g, int i);

// parsing utils
void	strip_eol(char *s);
int		is_ws(char c);
char	*skip_ws(char *s);
int		is_blank(char *s);
int		all_seen(t_config *cfg);
void	scan_map(t_game *g, int start, int last);
void	build_grid(t_game *g, int start);
void	validate_map(t_game *g);

// window init
void	init_window(t_game *g);
void	setup_hooks(t_game *g);
void	put_pixel(t_img *img, int x, int y, int color);
int		render(t_game *g);
void	init_ray(t_game *g, t_ray *r, int x);
void	init_step(t_game *g, t_ray *r);
void	run_dda(t_game *g, t_ray *r);

//draw view
int		wall_color(t_ray *r);
void	cast_rays(t_game *g);

// player set
void	init_player(t_game *g);
void	update_player(t_game *g);

// keys
int		key_press(int key, t_game *g);
int		key_release(int key, t_game *g);
int		focus_out(t_game *g);
void	try_move(t_game *g, double nx, double ny);

// Time
double	get_time(void);
double	frame_dt(t_game *g);

int		game_loop(t_game *g);

//texture drawing
void	set_tex_x(t_game *g, t_ray *r);
void	draw_wall(t_game *g, t_ray *r, int x);
int		tex_id(t_ray *r);
int		get_pixel(t_img *img, int x, int y);
void	load_textures(t_game *g);

#endif