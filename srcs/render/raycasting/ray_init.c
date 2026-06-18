/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 18:10:59 by hbrunet           #+#    #+#             */
/*   Updated: 2026/04/24 16:13:29 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d.h"

static void	init_ray_dir(int x, t_p *p)
{
	double	camera_x;

	camera_x = 2 * x / (double)WIDTH - 1;
	p->r.ray_dir.x = p->player.dir.x + p->player.plane.x * camera_x;
	p->r.ray_dir.y = p->player.dir.y + p->player.plane.y * camera_x;
}

static void	init_ray_steps_and_initial_delta_ray(t_p *p)
{
	if (p->r.ray_dir.x < 0)
	{
		p->r.step.x = -1;
		p->r.initial_delta_ray.x = (p->player.pos.x - p->r.map.x)
			* p->r.delta_ray.x;
	}
	else
	{
		p->r.step.x = 1;
		p->r.initial_delta_ray.x = (p->r.map.x + 1.0 - p->player.pos.x)
			* p->r.delta_ray.x;
	}
	if (p->r.ray_dir.y < 0)
	{
		p->r.step.y = -1;
		p->r.initial_delta_ray.y = (p->player.pos.y - p->r.map.y)
			* p->r.delta_ray.y;
	}
	else
	{
		p->r.step.y = 1;
		p->r.initial_delta_ray.y = (p->r.map.y + 1.0 - p->player.pos.y)
			* p->r.delta_ray.y;
	}
}

static void	init_ray_position(t_p *p)
{
	p->r.map.x = (int)p->player.pos.x;
	p->r.map.y = (int)p->player.pos.y;
}

static void	init_delta_ray(t_p *p)
{
	if (p->r.ray_dir.x)
		p->r.delta_ray.x = fabs(1 / p->r.ray_dir.x);
	else
		p->r.delta_ray.x = 1e30;
	if (p->r.ray_dir.y)
		p->r.delta_ray.y = fabs(1 / p->r.ray_dir.y);
	else
		p->r.delta_ray.y = 1e30;
}

void	init_new_ray(int x, t_p *p)
{
	p->r.hit = 0;
	init_ray_position(p);
	init_ray_dir(x, p);
	init_delta_ray(p);
	init_ray_steps_and_initial_delta_ray(p);
}
