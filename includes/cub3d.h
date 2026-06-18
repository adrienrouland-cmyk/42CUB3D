/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 12:50:56 by arouland          #+#    #+#             */
/*   Updated: 2026/06/18 11:37:57 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

/* ---------------------------------------------------------------------------*/
/* 		LIBRAIRIES															  */
/* ---------------------------------------------------------------------------*/

# include "libft/libft.h"
# include "minilibx-linux/mlx.h"
# include <stdlib.h>
# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <X11/keysym.h>
# include <X11/keysymdef.h>
# include <sys/time.h>
# include <stdbool.h>

// printf et bzero << A RETIRER
# include <strings.h>
# include <stdio.h>

/* ---------------------------------------------------------------------------*/
/* 		MACROS																  */
/* ---------------------------------------------------------------------------*/

# define FPS					60.0
# define FOV 					66.0
# define WIDTH 					1080
# define HEIGHT 				720

# define ON_KEYDOWN				2
# define ON_KEYUP				3
# define ON_DESTROY				17

/* --- GESTION DES TOUCHES CLIENT (AZERTY LINUX / MAC NATIVE) --- */
# ifdef __linux__
/* Configuration Linux / Docker (Clavier AZERTY mappé par XQuartz) */
#  define W                    122    // Touche physique 'Z' pour avancer
#  define A                    113    // Touche physique 'Q' pour aller à gauche
#  define S                    115    // Touche physique 'S' pour reculer
#  define D                    100    // Touche physique 'D' pour aller à droite
#  define LEFT                 65361  // Flèche gauche
#  define RIGHT                65363  // Flèche droite
#  define ESC                  65307  // Touche Échap
# else
/* Configuration Mac Native (Si compilé directement sur macOS sans Docker) */
#  define W                    13     // Code Mac pour avancer ('w' ou 'z')
#  define A                    0      // Code Mac pour aller à gauche ('a' ou 'q')
#  define S                    1      // Code Mac pour reculer
#  define D                    2      // Code Mac pour aller à droite
#  define LEFT                 123    // Flèche gauche
#  define RIGHT                124    // Flèche droite
#  define ESC                  53     // Touche Échap
# endif

# define MOVE_SPEED_FACTOR		3.0
# define ROTATE_SPEED_FACTOR	3.0

# define MARGIN					0.5
# define PI						3.14159265359

// COLORS
# define DEFAULT				0xffffff

/* ---------------------------------------------------------------------------*/
/* 		STRUCTURES															  */
/* ---------------------------------------------------------------------------*/

typedef enum e_wall_dir
{
	NORTH,
	SOUTH,
	EAST,
	WEST,
}					t_wall_dir;

typedef struct s_point
{
	int				x;
	int				y;
}					t_point;

typedef struct s_distance
{
	double			x;
	double			y;
}					t_distance;

typedef struct s_vector
{
	double			x;
	double			y;
}					t_vector;

typedef struct s_angle
{
	double			rad;
	double			deg;
}					t_angle;

typedef struct s_move
{
	bool			forward;
	bool			backward;
	bool			left;
	bool			right;
	bool			rotate_left;
	bool			rotate_right;
}					t_move;

typedef struct s_time
{
	struct timeval	current;
	struct timeval	old;
}					t_time;

typedef struct s_player
{
	t_vector		pos;
	t_vector		dir;
	t_angle			angle;
	t_move			move;
	t_vector		plane;
}					t_player;

typedef struct s_image
{
	void			*img_ptr;
	char			*addr;
	int				bpp;
	int				line_length;
	int				endian;
}					t_image;

typedef struct s_tex_img
{
	t_image			img;
	int				width;
	int				height;
}					t_tex_img;

typedef struct s_ray
{
	bool			is_wall_vertical;
	int				line_height;
	int				hit;
	int				start_y;
	int				end_y;
	int				w_color;
	int				side;
	int				text_x;
	int				text_y;
	int				line_length;
	double			perp_wall_distance;
	t_point			map;
	t_point			step;
	t_point			hit_pos;
	t_vector		ray_dir;
	t_distance		initial_delta_ray;
	t_distance		delta_ray;
	t_wall_dir		wall_dir;
	t_tex_img		*tex;
}					t_ray;

typedef struct s_map
{
	char			**map;
	char			*map_filename;
	int				map_height;
	int				map_width;
}					t_map;

typedef struct s_tex
{
	char			*so_path;
	char			*no_path;
	char			*ea_path;
	char			*we_path;
	t_tex_img		no_img;
	t_tex_img		so_img;
	t_tex_img		ea_img;
	t_tex_img		we_img;
	unsigned int	floor_color;
	unsigned int	ceiling_color;
}					t_tex;

typedef struct s_p
{
	bool			need_rendering;
	double			move_speed;
	double			rot_speed;
	void			*mlx_connection;
	void			*mlx_window;
	t_image			*img;
	t_tex			textures;
	t_map			map;
	t_player		player;
	t_time			time;
	t_ray			r;
}					t_p;

/* ---------------------------------------------------------------------------*/
/* 		FUNCTIONS															  */
/* ---------------------------------------------------------------------------*/

// Adrien ---------------------------------------------------------------------
// UTILS ---
void	exit_error(t_p *p, char *error);
void	free_map(char **map);

/* Cleaning */
void	free_textures_ptr(t_p *p);
void	free_textures_path(t_p *p);

// PARSING --- 

/* Init */
t_p		*init_parameters(void);
void	init_time(t_p *p);

/* Parsing */
void	ft_parsing(char **argv, t_p *p);

/* Parsing extract config */
void	extract_config(t_p *p, char *trimmed, char *line);

/* Parsing 2 */
int		is_map_line(char *line);
int		is_p_configurated(t_p *p);
void	add_map_line(t_p *p, t_list **linked_map, char *line);
int		get_max_line_len(t_list *lst);
char	**lst_to_map(t_list *lst);

/* Parsing 3 */
void	assign_plane_dir(t_p *p, double dir[2], double plane_x, double plane_y);

/* Parsing utils */
int		is_empty_line(char *line);
int		is_config_line(char *trimmed);
void	free_tab(char **tab);
void	free_partial_tab(char **tab, int count);
char	*extract_path(char *line, int gap);
char	*ft_trim_space(char *line);
int		rgb_to_int(t_p *p, char *rgb_str, char *line);
void	free_and_exit_error(char *to_free, t_p *p, char *error_msg);
void	parse_exit_error(t_p *p, char *line, t_list **linked_map, char *mess);
int		get_max_line_len(t_list *lst);
int		is_incorrect_map_line(char *trimmed);

/* Map Validation */
void	check_map_valid(t_p *p);

// Hugo ---------------------------------------------------------------------

//		General functions
void	init_window(t_p *p);
void	close_window(t_p *p);
void	ft_print_error(char *msg);
void	init_time(t_p *p);
void	extract_text_addr(t_p *p);

//		Raycasting functions
void	perform_raycasting(t_p *p);
void	init_new_ray(int x, t_p *p);

//		Event handling functions
int		handle_keydown(int keysym, t_p *p);
int		handle_keyup(int keysym, t_p *p);

//		Player movements functions
bool	is_next_pos_valid(int next_pos, char *pos_id, t_p *p);
bool	is_player_moving(t_p *p);
bool	move_player(t_p *p);
void	get_next_position(t_point *next_pos, char *move, t_p *p);
void	rotate_left(t_p *p);
void	rotate_right(t_p *p);

//		Image rendering functions
int		add_shade(int color, double distance);
void	set_texture(t_p *p);
void	draw_vertical_line(int x, int start_y, int end_y, t_p *p);
void	put_pixel_to_image(t_image *img, int x, int y, int color);

//		Color functions
int		create_trgb(unsigned char t,
			unsigned char r, unsigned char g, unsigned char b);
int		get_t(int trgb);
int		get_r(int trgb);
int		get_g(int trgb);
int		get_b(int trgb);
int		get_pixel_from_image(t_image *img, int x, int y);
int		get_pixel_color(t_p *p, int tex_y);
double	get_distance(t_p *p);

#endif