/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srayees <srayees@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:46:22 by srayees           #+#    #+#             */
/*   Updated: 2026/12/08 11:46:22 by srayees          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"
#include "../includes/structs.h"

static void	draw_square(t_game *game, t_square *square)
{
	int	i;
	int	j;

	i = 0;
	while (i < square->size)
	{
		j = 0;
		while (j < square->size)
		{
			put_pixel(game, square->px + j, square->py + i, square->color);
			j++;
		}
		i++;
	}
}

static void	draw_tile(t_game *game, t_square *square, char tile)
{
	if (tile == '1')
	{
		square->color[0] = 190;
		square->color[1] = 155;
		square->color[2] = 80;
	}
	else
	{
		square->color[0] = 24;
		square->color[1] = 26;
		square->color[2] = 34;
	}
	draw_square(game, square);
}

static void	draw_map_tiles(t_game *game, int scale)
{
	t_square	square;
	int			y;
	int			x;

	square.size = scale - 1;
	y = 0;
	while (game->map[y] && y < 24)
	{
		x = 0;
		while (game->map[y][x] && x < 32)
		{
			if (game->map[y][x] != ' ')
			{
				square.px = 16 + x * scale;
				square.py = 16 + y * scale;
				draw_tile(game, &square, game->map[y][x]);
			}
			x++;
		}
		y++;
	}
}

static void	draw_player(t_game *game, int scale)
{
	t_square	player;
	int			col[3];
	int			px;
	int			py;
	int			k;

	player.color[0] = 0;
	player.color[1] = 240;
	player.color[2] = 220;
	player.size = 5;
	px = 16 + (int)((game->player.x / (float)BLOCK) * scale);
	py = 16 + (int)((game->player.y / (float)BLOCK) * scale);
	player.px = px - 2;
	player.py = py - 2;
	draw_square(game, &player);
	col[0] = 255;
	col[1] = 215;
	col[2] = 0;
	k = 0;
	while (k < 12)
	{
		put_pixel(game, px + (int)(cosf(game->player.angle) * k),
			py + (int)(sinf(game->player.angle) * k), col);
		k++;
	}
}

void	draw_minimap(t_game *game)
{
	int	scale;

	if (!game || !game->map)
		return ;
	scale = 8;
	draw_map_tiles(game, scale);
	draw_player(game, scale);
}
