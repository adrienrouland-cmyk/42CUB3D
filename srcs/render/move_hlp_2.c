/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_hlp_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 15:26:02 by hbrunet           #+#    #+#             */
/*   Updated: 2026/04/24 15:30:56 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static void	get_forward_position(t_point *next_pos, t_p *p)
{
	next_pos->x = (int)(p->player.pos.x
			+ p->player.dir.x
			* (p->move_speed + MARGIN));
	next_pos->y = (int)(p->player.pos.y
			+ p->player.dir.y
			* (p->move_speed + MARGIN));
}

static void	get_backward_position(t_point *next_pos, t_p *p)
{
	next_pos->x = (int)(p->player.pos.x
			- p->player.dir.x
			* (p->move_speed + MARGIN));
	next_pos->y = (int)(p->player.pos.y
			- p->player.dir.y
			* (p->move_speed + MARGIN));
}

static void	get_right_position(t_point *next_pos, t_p *p)
{
	next_pos->x = (int)(p->player.pos.x
			+ p->player.plane.x
			* (p->move_speed + MARGIN));
	next_pos->y = (int)(p->player.pos.y
			+ p->player.plane.y
			* (p->move_speed + MARGIN));
}

static void	get_left_position(t_point *next_pos, t_p *p)
{
	next_pos->x = (int)(p->player.pos.x
			- p->player.plane.x
			* (p->move_speed + MARGIN));
	next_pos->y = (int)(p->player.pos.y
			- p->player.plane.y
			* (p->move_speed + MARGIN));
}

void	get_next_position(t_point *next_pos, char *move, t_p *p)
{
	if (ft_strncmp("forward", move, 2) == 0)
		get_forward_position(next_pos, p);
	else if (ft_strncmp("backward", move, 2) == 0)
		get_backward_position(next_pos, p);
	else if (ft_strncmp("right", move, 2) == 0)
		get_right_position(next_pos, p);
	else if (ft_strncmp("left", move, 2) == 0)
		get_left_position(next_pos, p);
	else
	{
		next_pos->x = -1;
		next_pos->y = -1;
	}
}
