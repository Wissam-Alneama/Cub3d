This project has been created as part of the 42 curriculum by *maryaada*, *walneama*.

# cub3D

A first-person 3D maze renderer written in C with MiniLibX, using the ray-casting technique of Wolfenstein 3D.

## Description

cub3D renders a textured 3D maze from a first-person view. It reads a scene description file (.cub), checks it, and lets the player walk and look around the map in real time. The project is inspired by Wolfenstein 3D, the first first-person shooter, and its goal is to explore ray casting, graphics programming with MiniLibX, and rigorous C (no leaks, no crashes, Norm-compliant code).

How it works:

1. The parser reads the .cub file, checks every element and the map, and stores the textures, colors and grid.
    
2. For each screen column, a ray is cast from the player into the map. A DDA (Digital Differential Analyzer) walks the ray tile by tile until it hits a wall.
    
3. The perpendicular distance to the wall sets the height of a vertical strip, and the exact hit position selects a column of the wall texture (north, south, east or west).
    
4. The strip is drawn between the ceiling and floor colors into an image, which is shown in the window once per frame.
    

Features:

- Four wall textures, one per facing direction (XPM files)
    
- Separate floor and ceiling colors
    
- Smooth movement and rotation, independent of the frame rate
    
- Wall collisions with a small margin, with sliding along walls
    
- A strict parser that rejects every malformed file with Error and a clear message
    
- Clean exit on ESC or the window’s red cross, with all memory freed
    

The bonus part was not implemented.

## Instructions

### Requirements

- Linux with an X server (tested on Ubuntu 22.04; Xorg is the most reliable session type)
    
- cc (gcc), make, and the X11 development packages MiniLibX needs:
    

sudo apt update  
sudo apt install build-essential make xorg libxext-dev libx11-dev libbsd-dev zlib1g-dev

The MiniLibX sources are included in minilibx-linux/, and libft in libft/. Both are built by the project’s Makefile.

### Compilation

make          # builds libft, MiniLibX and ./cub3D  
make clean    # removes object files  
make fclean   # also removes libft.a and ./cub3D  
make re       # full rebuild

Flags: cc -Wall -Wextra -Werror. A second make does nothing if no file changed.

### Execution

./cub3D maps/good/big.cub

The only argument is a scene file ending in .cub. Texture paths inside the file are relative to the directory you run the program from, so start it from the project root.

If the file has any error, the program prints Error, a message on the next line, and exits with status 1 without opening a window.

### Controls

|Key|Action|
|---|---|
|W / S|Move forward / backward|
|A / D|Strafe left / right|
|Left / Right arrow|Turn left / right|
|ESC|Quit|
|Window’s red cross|Quit|

Holding two movement keys at once works, and diagonal movement is not faster than straight movement.

## Scene file format

A .cub file has six elements, in any order, followed by the map, which must come last.

NO ./textures/n.xpm  
SO ./textures/s.xpm  
WE ./textures/w.xpm  
EA ./textures/e.xpm  
  
F 220,100,0  
C 225,30,0  
  
1111111111
1000000001
110N000001
1000000001
1111111111

### Elements

|Identifier|Value|Meaning|
|---|---|---|
|NO, SO, WE, EA|Path to an .xpm file|Wall texture for each facing direction|
|F|R,G,B|Floor color|
|C|R,G,B|Ceiling color|

- Each element must appear exactly once. Duplicates, unknown identifiers and missing elements are errors.
    
- Elements can be separated by any number of blank lines, and by spaces or tabs between the identifier and its value.
    
- A texture path must exist and the file must start with the /* XPM */ signature. A path with spaces in it is rejected.
    
- Colors are three integers from 0 to 255 separated by single commas, with no spaces around the commas (220,100,0, not 220, 100, 0).
    

### Map rules

|Character|Meaning|
|---|---|
|1|Wall|
|0|Empty floor|
|N, S, E, W|Player start and initial facing direction (exactly one)|
|space|Outside the maze, or a hole enclosed by walls|

- The map must be the last element of the file. Blank lines after it are ignored, but an empty line inside it is an error.
    
- Rows can have different lengths. Short rows are padded with spaces, so the map is read as it looks in the file.
    
- The map must be closed: no 0 or player tile may touch a space or the edge of the map, up, down, left or right.
    
- Any other character, including a tab, is an error.
    
- Windows line endings (\r\n) are accepted.
    

### Textures

The textures are XPM files, 64x64 or 128x128 and seamless looks best. To convert an image:

convert wall.png wall.xpm

## Project structure

|Path|Role|
|---|---|
|cubed.h|Constants, structs (t_game owns everything) and prototypes|
|main.c|Entry point: parse, initialize, run the loop, clean up|
|error.c|error_exit and free_game, the single cleanup path for every exit|
|parsing/parse_file.c|Reads the file, checks the extension, drives the parsing steps|
|parsing/parse_element.c|Parses NO, SO, WE, EA lines and checks the XPM signature|
|parsing/parse_color.c|Parses and range-checks F and C colors|
|parsing/parse_map.c|Cuts the map out of the file|
|parsing/map_scan.c|Checks map characters, finds the player, builds the padded grid|
|parsing/map_check.c|Verifies the map is closed by walls|
|parsing/parse_utils.c|Whitespace helpers and line-ending removal|
|window.c|MiniLibX window, frame image and put_pixel|
|close_window.c|Registers the event hooks (keys, close, focus, expose, loop)|
|input.c|Key press and release handlers, one flag per key|
|game_loop.c|Per-frame function: update the player, then render|
|player.c|Initial position, direction and camera plane from the spawn|
|movement.c|Movement with collision, and rotation|
|time_utils.c|Clock and frame time used to make movement frame-rate independent|
|raycast.c|Ray setup, DDA wall search, column drawing|
|load_texture.c|Loads the XPM textures and draws textured wall strips|
|render_game.c|Draws the frame and puts it in the window|
|libft/, minilibx-linux/|Our libft and the MiniLibX sources, built by the Makefile|
|maps/good/, maps/bad/|Valid and invalid scene files used for testing|
|textures/|The four XPM wall textures|

## Technical choices

|Topic|Choice|Reason|
|---|---|---|
|State|One t_game struct holds everything, with no global variables|The Norm forbids globals, and one owner makes one cleanup function possible|
|Cleanup|error_exit and normal exit both call free_game, which is safe at any point because the struct starts zeroed|No leaks on any path, including errors that happen after the window exists|
|Quitting|ESC and the red cross call mlx_loop_end, and main frees everything after the loop|Both exits share one path|
|Closed-map check|Every 0 and the player tile must have no space and no map edge among its 4 neighbors|The DDA only moves between tiles that share an edge, so 4 neighbors is enough|
|Whitespace|Spaces and tabs separate header tokens. A tab inside the map is an error. \r is stripped from line ends|The map is read as it looks, where a tab has no clear width|
|Colors|No spaces around the commas (220,100,0)|A strict format keeps the parser simple and predictable|
|Textures|The parser checks the file exists and starts with /* XPM */. mlx_xpm_file_to_image does the full check at load time|Catches empty, text and directory paths early, and invalid XPM bodies at load, both through error_exit|
|Face naming|A texture is named after the direction you are looking in when you see it: the wall ahead when facing north uses NO|Matches what you expect on screen. The opposite convention is also valid|
|Field of view|The camera plane is 0.66 times the direction, about 66 degrees|The classic ray-casting value, set in set_dir|
|Distance|Perpendicular distance, not straight-line distance|Removes the fisheye distortion with no square root|
|Rendering|The frame is built in an MLX image and displayed once per frame|mlx_pixel_put is far too slow|
|Window size|WIN_W and WIN_H are constants (600 x 600)|One place to change resolution and ray count|
|Speed|MOVE_SPEED 3.0 tiles per second, ROT_SPEED 2.0 radians per second, both multiplied by the time since the last frame|Same speed on any machine. The time step is capped at 0.1 s so a stall cannot throw the player through a wall|
|Input|Key events only set or clear a flag per key. The frame loop reads the flags. Losing window focus clears them all|Smooth movement, several keys at once, and no stuck keys|
|Collision|The player’s center must stay HIT_MARGIN (0.2 tiles) from any wall, tested on four corners, separately for x and y|The player never stands inside a wall, never gets close enough to break the wall-height formula, and slides along walls|

## Resources

### References

- [Lode Vandevenne, Raycasting tutorial](https://lodev.org/cgtutor/raycasting.html): the standard reference for the camera plane, DDA and texture mapping
    
- [MiniLibX for Linux (42Paris)](https://github.com/42Paris/minilibx-linux): sources and README
    
- [42 Docs: MiniLibX](https://harm-smits.github.io/42docs/libs/minilibx): events, images and hooks
    
- The original Wolfenstein 3D, linked from the subject: http://users.atw.hu/wolf3d/
    
- man 3 math and the X11 X.h header for event and mask values
    
- [Wolfenstein Raycasting Video](https://www.youtube.com/watch?v=eOCQfxRQ2pY)
- [Medium article](https://devabdilah.medium.com/3d-ray-casting-game-with-cub3d-7a116376056a)