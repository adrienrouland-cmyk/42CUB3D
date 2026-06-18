/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting_hlp.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 15:32:01 by hbrunet           #+#    #+#             */
/*   Updated: 2026/04/28 15:49:09 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

t_tex_img	*get_wall_texture(t_p *p)
{
	if (p->r.side == 1)
	{
		if (p->r.step.y > 0)
			return (&p->textures.no_img);
		else
			return (&p->textures.so_img);
	}
	else
	{
		if (p->r.step.x > 0)
			return (&p->textures.we_img);
		else
			return (&p->textures.ea_img);
	}
}

void	set_texture(t_p *p)
{
	double	wall_x;

	p->r.tex = get_wall_texture(p);
	if (p->r.side == 0)
		wall_x = p->player.pos.y + p->r.perp_wall_distance * p->r.ray_dir.y;
	else
		wall_x = p->player.pos.x + p->r.perp_wall_distance * p->r.ray_dir.x;
	wall_x -= floor(wall_x);
	p->r.text_x = (int)(wall_x * (double)p->r.tex->width);
	if (p->r.side == 0 && p->r.ray_dir.x > 0)
		p->r.text_x = p->r.tex->width - p->r.text_x - 1;
	if (p->r.side == 1 && p->r.ray_dir.y < 0)
		p->r.text_x = p->r.tex->width - p->r.text_x - 1;
}
