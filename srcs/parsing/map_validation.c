/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 16:40:17 by arouland          #+#    #+#             */
/*   Updated: 2026/06/01 14:36:08 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	assign_pos_dir(t_p *p, int *x, int *y, int *p_count)
{
	double	plan;

	plan = tan((FOV * PI / 180.0) / 2);
	p->player.pos.x = *x + 0.5;
	p->player.pos.y = *y + 0.5;
	if (p->map.map[*y][*x] == 'N')
		assign_plane_dir(p, (double []){0.0, -1.0}, plan, 0.0);
	else if (p->map.map[*y][*x] == 'S')
		assign_plane_dir(p, (double []){0.0, 1.0}, -plan, 0.0);
	else if (p->map.map[*y][*x] == 'E')
		assign_plane_dir(p, (double []){1.0, 0.0}, 0.0, plan);
	else if (p->map.map[*y][*x] == 'W')
		assign_plane_dir(p, (double []){-1.0, 0.0}, 0.0, -plan);
	(*p_count)++;
	p->map.map[*y][*x] = '0';
}

int	check_chars_assign_player(t_p *p)
{
	int	x;
	int	y;
	int	p_count;

	y = 0;
	p_count = 0;
	while (p->map.map[y])
	{
		x = -1;
		while (p->map.map[y][++x])
		{
			if (p->map.map[y][x] != '0'
				&& p->map.map[y][x] != '1' && p->map.map[y][x] != ' '
				&& p->map.map[y][x] != 'N' && p->map.map[y][x] != 'S'
				&& p->map.map[y][x] != 'E' && p->map.map[y][x] != 'W')
				return (1);
			if (p->map.map[y][x] == 'N' || p->map.map[y][x] == 'S'
				|| p->map.map[y][x] == 'W' || p->map.map[y][x] == 'E')
				assign_pos_dir(p, &x, &y, &p_count);
		}
		y++;
	}
	if (p_count != 1)
		return (1);
	return (0);
}

int	check_is_map_walled(t_p *p)
{
	int	y;
	int	x;

	y = 0;
	while (y < p->map.map_height)
	{
		x = 0;
		while (x < p->map.map_width)
		{
			if (p->map.map[y][x] == '0')
			{
				if (y == 0 || x == 0 || y == p->map.map_height -1
					|| x == p->map.map_width - 1)
					return (1);
				if (p->map.map[y - 1][x] == ' '
					|| p->map.map[y + 1][x] == ' '
					|| p->map.map[y][x - 1] == ' '
					|| p->map.map[y][x + 1] == ' ')
					return (1);
			}
			x++;
		}
		y++;
	}
	return (0);
}

void	set_map_size(t_p *p)
{
	int	i;

	i = 0;
	p->map.map_height = 0;
	p->map.map_width = 0;
	while (p->map.map[i])
	{
		if (ft_strlen(p->map.map[i]) > p->map.map_width)
			p->map.map_width = ft_strlen(p->map.map[i]);
		p->map.map_height++;
		i++;
	}
}

void	check_map_valid(t_p *p)
{
	set_map_size(p);
	if (check_chars_assign_player(p) == 1)
		exit_error(p, "Invalid map");
	if (check_is_map_walled(p) == 1)
		exit_error(p, "Invalid map: not closed by walls");
}
