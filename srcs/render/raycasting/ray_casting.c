/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 18:07:00 by arouland          #+#    #+#             */
/*   Updated: 2026/04/24 15:31:26 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d.h"

static void	perform_dda(t_p *p)
{
	while (p->r.hit == 0)
	{
		if (p->r.initial_delta_ray.x < p->r.initial_delta_ray.y)
		{
			p->r.initial_delta_ray.x += p->r.delta_ray.x;
			p->r.map.x += p->r.step.x;
			p->r.side = 0;
		}
		else
		{
			p->r.initial_delta_ray.y += p->r.delta_ray.y;
			p->r.map.y += p->r.step.y;
			p->r.side = 1;
		}
		if (p->map.map[p->r.map.y][p->r.map.x] == '1')
		{
			p->r.hit_pos.x = p->r.map.x;
			p->r.hit_pos.y = p->r.map.y;
			if (p->r.initial_delta_ray.y < p->r.initial_delta_ray.x)
				p->r.is_wall_vertical = true;
			else
				p->r.is_wall_vertical = false;
			p->r.hit = 1;
		}
	}
}

static void	correct_wall_dist(t_p *p)
{
	if (p->r.side == 0)
		p->r.perp_wall_distance = p->r.initial_delta_ray.x - p->r.delta_ray.x;
	else
		p->r.perp_wall_distance = p->r.initial_delta_ray.y - p->r.delta_ray.y;
}

static void	cast_a_ray(int x, t_p *p)
{
	init_new_ray(x, p);
	perform_dda(p);
	correct_wall_dist(p);
}

static void	set_line_px_infos(t_p *p, int *start_y, int *end_y)
{
	p->r.line_height = (int)(HEIGHT / p->r.perp_wall_distance);
	(*start_y) = HEIGHT / 2 - p->r.line_height / 2;
	if ((*start_y) < 0)
		(*start_y) = 0;
	(*end_y) = HEIGHT / 2 + p->r.line_height / 2;
	if ((*end_y) >= HEIGHT)
		(*end_y) = HEIGHT - 1;
}

void	perform_raycasting(t_p *p)
{
	int		x;
	int		start_y;
	int		end_y;

	x = 0;
	start_y = 0;
	end_y = 0;
	while (x < WIDTH)
	{
		cast_a_ray(x, p);
		set_line_px_infos(p, &start_y, &end_y);
		set_texture(p);
		draw_vertical_line(x, start_y, end_y, p);
		x++;
	}
}
