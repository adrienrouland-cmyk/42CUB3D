/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_hlp.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 15:13:10 by hbrunet           #+#    #+#             */
/*   Updated: 2026/04/24 15:27:00 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static bool	is_next_pos_in_map(int next_pos, char *pos_id, t_p *p)
{
	if (ft_strncmp("x", pos_id, 2) == 0)
	{
		if (next_pos >= 0 && next_pos < p->map.map_width)
			return (true);
		return (false);
	}
	else if (ft_strncmp("y", pos_id, 2) == 0)
	{
		if (next_pos >= 0 && next_pos < p->map.map_height)
			return (true);
		return (false);
	}
	else
		return (false);
}

static bool	is_next_pos_on_floor(int next_pos, char *pos_id, t_p *p)
{
	if (ft_strncmp("x", pos_id, 2) == 0)
	{
		if (p->map.map[(int)p->player.pos.y][next_pos] == '0')
			return (true);
		return (false);
	}
	else if (ft_strncmp("y", pos_id, 2) == 0)
	{
		if (p->map.map[next_pos][(int)p->player.pos.x] == '0')
			return (true);
		return (false);
	}
	else
		return (false);
}

bool	is_next_pos_valid(int next_pos, char *pos_id, t_p *p)
{
	if (ft_strncmp("x", pos_id, 2) == 0)
	{
		if (is_next_pos_in_map(next_pos, "x", p)
			&& is_next_pos_on_floor(next_pos, "x", p))
			return (true);
		return (false);
	}
	else if (ft_strncmp("y", pos_id, 2) == 0)
	{
		if (is_next_pos_in_map(next_pos, "y", p)
			&& is_next_pos_on_floor(next_pos, "y", p))
			return (true);
		return (false);
	}
	else
		return (false);
}

bool	is_player_moving(t_p *p)
{
	if (p->player.move.forward
		|| p->player.move.backward
		|| p->player.move.right
		|| p->player.move.left
		|| p->player.move.rotate_right
		|| p->player.move.rotate_left)
		return (true);
	return (false);
}
