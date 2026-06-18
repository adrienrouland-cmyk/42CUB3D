/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 18:04:55 by hbrunet           #+#    #+#             */
/*   Updated: 2026/04/24 15:15:43 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static void	move_forward(t_p *p)
{
	t_point	next_pos;

	get_next_position(&next_pos, "forward", p);
	if (is_next_pos_valid(next_pos.x, "x", p))
		p->player.pos.x += p->player.dir.x * p->move_speed;
	if (is_next_pos_valid(next_pos.y, "y", p))
		p->player.pos.y += p->player.dir.y * p->move_speed;
}

static void	move_backward(t_p *p)
{
	t_point	next_pos;

	get_next_position(&next_pos, "backward", p);
	if (is_next_pos_valid(next_pos.x, "x", p))
		p->player.pos.x -= p->player.dir.x * p->move_speed;
	if (is_next_pos_valid(next_pos.y, "y", p))
		p->player.pos.y -= p->player.dir.y * p->move_speed;
}

static void	move_right(t_p *p)
{
	t_point	next_pos;

	get_next_position(&next_pos, "right", p);
	if (is_next_pos_valid(next_pos.x, "x", p))
		p->player.pos.x += p->player.plane.x * p->move_speed;
	if (is_next_pos_valid(next_pos.y, "y", p))
		p->player.pos.y += p->player.plane.y * p->move_speed;
}

static void	move_left(t_p *p)
{
	t_point	next_pos;

	get_next_position(&next_pos, "left", p);
	if (is_next_pos_valid(next_pos.x, "x", p))
		p->player.pos.x -= p->player.plane.x * p->move_speed;
	if (is_next_pos_valid(next_pos.y, "y", p))
		p->player.pos.y -= p->player.plane.y * p->move_speed;
}

bool	move_player(t_p *p)
{
	bool	moved;

	moved = is_player_moving(p);
	if (p->player.move.forward)
		move_forward(p);
	if (p->player.move.backward)
		move_backward(p);
	if (p->player.move.left)
		move_left(p);
	if (p->player.move.right)
		move_right(p);
	if (p->player.move.rotate_right)
		rotate_right(p);
	if (p->player.move.rotate_left)
		rotate_left(p);
	return (moved);
}
