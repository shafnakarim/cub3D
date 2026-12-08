/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srayees <srayees@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:46:22 by srayees           #+#    #+#             */
/*   Updated: 2026/12/08 11:46:22 by srayees          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"
#include "../includes/structs.h"

static void	move_utils(t_game *game, float c_ang, float s_ang, int speed);
static int	is_wall_box(t_game *game, float x, float y);

void	init_player(t_player *player, t_img *img)
{
	float	x;
	float	y;

	if (!player)
		return ;
	x = img->map->player_x;
	y = img->map->player_y;
	player->x = BLOCK * (x + 0.5f);
	player->y = BLOCK * (y + 0.5f);
	if (img->map->player_orientation == 'N')
		player->angle = (3 * PI) / 2;
	if (img->map->player_orientation == 'S')
		player->angle = PI / 2;
	if (img->map->player_orientation == 'W')
		player->angle = PI;
	if (img->map->player_orientation == 'E')
		player->angle = 0;
	player->key_up = false;
	player->key_down = false;
	player->key_left = false;
	player->key_right = false;
	player->left_rotate = false;
	player->right_rotate = false;
	player->prev_mouse_x = -1;
}

void	move_player(t_player *player, t_game *game)
{
	int		speed;
	float	angle_speed;
	float	cos_angle;
	float	sin_angle;

	speed = 3;
	angle_speed = 0.03f;
	if (player->left_rotate)
		player->angle -= angle_speed;
	if (player->right_rotate)
		player->angle += angle_speed;
	if (player->angle >= 2 * PI)
		player->angle -= 2 * PI;
	if (player->angle < 0)
		player->angle += 2 * PI;
	cos_angle = cos(player->angle);
	sin_angle = sin(player->angle);
	move_utils(game, cos_angle, sin_angle, speed);
}

static int	is_wall_box(t_game *game, float x, float y)
{
	float	m;

	m = 10.0f;
	if (game->map[(int)((y - m) / BLOCK)][(int)((x - m) / BLOCK)] == '1')
		return (1);
	if (game->map[(int)((y - m) / BLOCK)][(int)((x + m) / BLOCK)] == '1')
		return (1);
	if (game->map[(int)((y + m) / BLOCK)][(int)((x - m) / BLOCK)] == '1')
		return (1);
	if (game->map[(int)((y + m) / BLOCK)][(int)((x + m) / BLOCK)] == '1')
		return (1);
	return (0);
}

static void	move_or_collide(float new_x, float new_y, t_game *game)
{
	t_player	*player;
	float		prev_x;
	float		prev_y;

	player = &game->player;
	prev_x = player->x;
	prev_y = player->y;
	player->y = new_y;
	if (is_wall_box(game, player->x, player->y))
		player->y = prev_y;
	player->x = new_x;
	if (is_wall_box(game, player->x, player->y))
		player->x = prev_x;
}

static void	move_utils(t_game *game, float c_ang, float s_ang, int speed)
{
	t_player	*player;
	float		cos_speed;
	float		sin_speed;

	player = &game->player;
	cos_speed = c_ang * speed;
	sin_speed = s_ang * speed;
	if (game && game->player.key_up)
		move_or_collide(player->x + cos_speed, player->y + sin_speed, game);
	if (game && game->player.key_down)
		move_or_collide(player->x - cos_speed, player->y - sin_speed, game);
	if (game && game->player.key_left)
		move_or_collide(player->x + sin_speed, player->y - cos_speed, game);
	if (game && game->player.key_right)
		move_or_collide(player->x - sin_speed, player->y + cos_speed, game);
}
