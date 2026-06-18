/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 17:59:54 by arouland          #+#    #+#             */
/*   Updated: 2026/04/28 15:30:52 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

double	get_distance(t_p *p)
{
	double	distance;
	double	diagonale;

	diagonale = sqrt((double)p->map.map_width * (double)p->map.map_width
			+ (double)p->map.map_height * (double)p->map.map_height);
	distance = 1.0 - ((double)p->r.perp_wall_distance / diagonale);
	return (distance);
}

static void	draw_ceiling(int x, int start_y, int *i, t_p *p)
{
	while (*i < start_y)
	{
		put_pixel_to_image(p->img, x, *i, add_shade(p->textures.ceiling_color,
				1.0 - (double)(*i) / ((double)HEIGHT / 2.0)));
		(*i)++;
	}
}

static void	draw_floor(int x, int *i, t_p *p)
{
	while (*i < HEIGHT)
	{
		put_pixel_to_image(p->img, x, *i, add_shade(p->textures.floor_color,
				1.0 - ((double)HEIGHT - (double)(*i))
				/ ((double)HEIGHT / 2.0)));
		(*i)++;
	}
}

void	draw_vertical_line(int x, int start_y, int end_y, t_p *p)
{
	int		i;
	int		tex_y;
	double	step;
	double	tex_pos;
	int		color;

	step = 1.0 * p->r.tex->height / p->r.line_height;
	tex_pos = (start_y - HEIGHT / 2 + p->r.line_height / 2) * step;
	i = 0;
	draw_ceiling(x, start_y, &i, p);
	while (i <= end_y)
	{
		tex_y = (int)tex_pos & (p->r.tex->height - 1);
		tex_pos += step;
		color = get_pixel_color(p, tex_y);
		put_pixel_to_image(p->img, x, i, color);
		i++;
	}
	draw_floor(x, &i, p);
}
