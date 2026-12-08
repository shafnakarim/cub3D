/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: srayees <srayees@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 11:46:22 by srayees           #+#    #+#             */
/*   Updated: 2026/12/08 11:46:22 by srayees          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static void	ft_clean_walls(t_game *game);
static void	ft_clean_wall(t_game *game, t_tex *wall);

void	ft_exit_code(t_game *game, int code)
{
	if (!game)
		exit(code);
	if (game->img_struct)
		free_all(game->img_struct);
	ft_clean_walls(game);
	if (game->img)
		mlx_destroy_image(game->mlx, game->img);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	exit(code);
}

int	ft_exitgame(t_game *game)
{
	ft_exit_code(game, 0);
	return (0);
}

static void	ft_clean_wall(t_game *game, t_tex *wall)
{
	if (!wall)
		return ;
	if (wall->img)
		mlx_destroy_image(game->mlx, wall->img);
	free(wall);
}

static void	ft_clean_walls(t_game *game)
{
	if (!game)
		return ;
	ft_clean_wall(game, game->n_wall);
	ft_clean_wall(game, game->s_wall);
	ft_clean_wall(game, game->e_wall);
	ft_clean_wall(game, game->w_wall);
}
