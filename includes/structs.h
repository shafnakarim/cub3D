/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structs.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srayees <srayees@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:46:22 by srayees           #+#    #+#             */
/*   Updated: 2026/12/08 11:46:22 by srayees          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTS_H
# define STRUCTS_H

# include "cub3d.h"

# define TRUE 1
# define FALSE 0

enum e_erro_identifier
{
	ERR_ARGS = 1,
	ERR_MALLOC,
	ERR_TEXT,
	ERR_RGB,
	ERR_MAP,
	ERR_GAME,
	ERR_WALL_TEX,
};

enum e_player_orientation_identifier
{
	NORTH = 78,
	SOUTH = 83,
	WEST = 87,
	EAST = 69,
};

/* ************************************************************************** */
/*                                  Structs                                   */
/* ************************************************************************** */

typedef struct s_map
{
	int		found;
	int		height;
	char	**grid;
	int		player_x;
	int		player_y;
	int		player_orientation;
}		t_map;

typedef struct s_img
{
	int		fd;
	char	*line;
	char	*n_wall;
	char	*s_wall;
	char	*w_wall;
	char	*e_wall;
	int		*floor;
	int		*ceiling;
	t_map	*map;
}		t_img;

/*Holds the player's info*/

typedef struct s_player
{
	float	x;
	float	y;
	float	angle;
	bool	key_up;
	bool	key_down;
	bool	key_left;
	bool	key_right;
	bool	left_rotate;
	bool	right_rotate;
	int		prev_mouse_x;
}	t_player;

/*Holds the texture's info*/

typedef struct s_tex
{
	void	*img;
	char	*data;
	int		width;
	int		height;
	int		bpp;
	int		size_line;
}	t_tex;

/*Holds the cast ray's info*/

typedef struct s_ray
{
	float	dir_x;
	float	dir_y;
	float	plane_x;
	float	plane_y;
	float	camera;
	float	ray_dir_x;
	float	ray_dir_y;
}	t_ray;

/*Holds the info for column calculations*/

typedef struct s_column
{
	t_tex	*tex;
	float	wall_x;
	int		line_height;
	int		start;
	int		end;
	int		tex_x;
	int		tex_y;
	int		color[3];
	int		y;
	int		tex_index;
}	t_column;

/*Holds the info for DDA calculations*/

typedef struct s_square
{
	int	px;
	int	py;
	int	size;
	int	color[3];
}	t_square;

typedef struct s_dda
{
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
	float	pos_x;
	float	pos_y;
	float	side_dist_x;
	float	side_dist_y;
	float	delta_dist_x;
	float	delta_dist_y;
	float	perp_dist;
}	t_dda;

/*Game loop master struct*/

typedef struct s_game
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*data;
	int			bpp;
	int			size_line;
	int			endian;
	char		**map;
	t_player	player;
	t_tex		*n_wall;
	t_tex		*s_wall;
	t_tex		*e_wall;
	t_tex		*w_wall;
	t_img		*img_struct;
}	t_game;

#endif
