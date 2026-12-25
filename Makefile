NAME   = cub3D
CC     = cc
CFLAGS = -Wall -Wextra -Werror -I. -Ilibft # -Lminilibx-linux 
LIBS   = -Llibft -lft -lm -L$(MLXDIR) -lmlx -lXext -lX11
MLXDIR = minilibx-linux

SRCS   = main.c error.c \
         parsing/parse_file.c parsing/parse_utils.c \
         parsing/parse_element.c parsing/parse_color.c \
		 parsing/parse_map.c parsing/map_scan.c parsing/map_check.c \
		 close_window.c window.c render_game.c player.c raycast.c init_ray.c input.c movement.c movement_utils.c time_utils.c game_loop.c load_texture.c
OBJS   = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(MAKE) -C libft
	$(MAKE) -C $(MLXDIR)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

%.o: %.c cubed.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C libft clean
	rm -f $(OBJS)

fclean: clean
	$(MAKE) -C libft fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re