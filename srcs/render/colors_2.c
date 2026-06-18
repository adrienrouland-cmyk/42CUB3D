/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colors_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 12:49:44 by hbrunet           #+#    #+#             */
/*   Updated: 2026/04/28 15:33:01 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	create_trgb(unsigned char t, unsigned char r,
	unsigned char g, unsigned char b)
{
	return (*(int *)(unsigned char [4]){b, g, r, t});
}

int	add_shade(int color, double distance)
{
	int				new_color;
	unsigned char	t;
	unsigned char	r;
	unsigned char	g;
	unsigned char	b;

	if (distance == 0)
		return (color);
	else
	{
		t = get_t(color);
		r = (double)get_r(color) * distance;
		g = (double)get_g(color) * distance;
		b = (double)get_b(color) * distance;
		new_color = create_trgb(t, r, g, b);
		return (new_color);
	}
}

int	get_pixel_from_image(t_image *img, int x, int y)
{
	int		color;
	int		memory_offset;

	memory_offset = (y * img->line_length + x * (img->bpp / 8));
	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return (DEFAULT);
	color = *(unsigned int *)(img->addr + memory_offset);
	return (color);
}

int	get_pixel_color(t_p *p, int tex_y)
{
	int		color;
	int		shaded_color;
	double	distance;

	distance = get_distance(p);
	color = get_pixel_from_image(&p->r.tex->img, p->r.text_x, tex_y);
	shaded_color = add_shade(color, distance);
	return (shaded_color);
}
