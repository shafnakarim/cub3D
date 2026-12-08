/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srayees <srayees@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:46:22 by srayees           #+#    #+#             */
/*   Updated: 2026/12/08 11:46:22 by srayees          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAME_H
# define GAME_H

# include "structs.h"
# include "cub3d.h"

/* ************************************************************************** */
/*                                  Macros                                    */
/* ************************************************************************** */

# define WIDTH 1200
# define HEIGHT 800
# define BLOCK 64

# define PI 3.14159265359

/* ************************************************************************** */
/*                             Render Functions                               */
/* ************************************************************************** */

/*Player movement*/
void	move_player(t_player *player, t_game *game);
int		key_release(int keycode, t_player *player);
int		key_press(int keycode, t_game *game);
int		mouse_move(int x, int y, t_game *game);

/*Initializations*/
int		init_game(t_game *game, t_img *img);
void	init_player(t_player *player, t_img *img);

/*DDA algorithm*/
void	dda(t_game *game, t_ray *ray, int col);

/*Drawing*/
int		draw_loop(t_game *game);
void	draw_background(t_game *game);
void	draw_minimap(t_game *game);
void	draw_tex(t_game *game, t_dda *dda, t_ray *ray, int col);
void	put_pixel(t_game *game, int x, int y, int *color);

/*Exit game*/
int		ft_exitgame(t_game *game);
void	ft_exit_code(t_game *game, int code);

/* ************************************************************************** */
/*                                  Parser Func                               */
/* ************************************************************************** */

void	verify_conf(t_img *img);
void	verify_arg(char *line);
void	parse_cub_file(char *file, t_img *img);
void	start_map(t_img *img);
void	init_map(t_map *map);
void	init_img(t_img *img);
t_img	*init_struct(void);

/* Parse conf */

void	get_conf(t_img *img);
void	parse_texture(t_img *img, int pos);
void	parse_rgb(t_img *img, int *rgb, int pos);

/* Parse map */

void	verify_map(t_img *img);
int		ft_fill(char **map, int y, int x, int height);
int		is_map(t_img *img);

/* ************************************************************************** */
/*                                  Str utils                                 */
/* ************************************************************************** */

int		ft_strlen(char *c);
int		ft_strchr(char *s, int c);
int		ft_strncmp(char *s1, char *s2, int n);
char	*get_next_line(int fd);
char	*get_line(char *str);
int		ft_isspace(char c);

/* ************************************************************************** */
/*                                  Error  Func                               */
/* ************************************************************************** */

void	ft_error(t_img *img, int type_error);
void	free_all(t_img *img);
void	free_map(t_map *map);
void	free_db_str(char **db_str);

void	print_parse(t_img *img);

#endif
