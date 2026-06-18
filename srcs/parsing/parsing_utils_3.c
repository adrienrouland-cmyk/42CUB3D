/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_3.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:45:17 by arouland          #+#    #+#             */
/*   Updated: 2026/06/01 14:42:17 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	assign_plane_dir(t_p *p, double dir[2], double plane_x, double plane_y)
{
	p->player.dir.x = dir[0];
	p->player.dir.y = dir[1];
	p->player.plane.x = plane_x;
	p->player.plane.y = plane_y;
}

int	is_incorrect_map_line(char *trimmed)
{
	int	x;

	x = 0;
	while (trimmed[x])
	{
		if (trimmed[x] != '0'
			&& trimmed[x] != '1' && trimmed[x] != ' '
			&& trimmed[x] != 'N' && trimmed[x] != 'S'
			&& trimmed[x] != 'E' && trimmed[x] != 'W')
			return (1);
		x++;
	}
	return (0);
}
