/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 18:05:46 by hbrunet           #+#    #+#             */
/*   Updated: 2026/04/24 15:29:33 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	rotate_right(t_p *p)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = p->player.dir.x;
	p->player.dir.x = p->player.dir.x
		* cos(p->rot_speed)
		- p->player.dir.y
		* sin(p->rot_speed);
	p->player.dir.y = old_dir_x
		* sin(p->rot_speed)
		+ p->player.dir.y
		* cos(p->rot_speed);
	old_plane_x = p->player.plane.x;
	p->player.plane.x = p->player.plane.x
		* cos(p->rot_speed)
		- p->player.plane.y
		* sin(p->rot_speed);
	p->player.plane.y = old_plane_x
		* sin(p->rot_speed)
		+ p->player.plane.y
		* cos(p->rot_speed);
}

void	rotate_left(t_p *p)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = p->player.dir.x;
	p->player.dir.x = p->player.dir.x
		* cos(-p->rot_speed)
		- p->player.dir.y
		* sin(-p->rot_speed);
	p->player.dir.y = old_dir_x
		* sin(-p->rot_speed)
		+ p->player.dir.y
		* cos(-p->rot_speed);
	old_plane_x = p->player.plane.x;
	p->player.plane.x = p->player.plane.x
		* cos(-p->rot_speed)
		- p->player.plane.y
		* sin(-p->rot_speed);
	p->player.plane.y = old_plane_x
		* sin(-p->rot_speed)
		+ p->player.plane.y
		* cos(-p->rot_speed);
}
