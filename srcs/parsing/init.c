/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 13:07:22 by arouland          #+#    #+#             */
/*   Updated: 2026/04/28 12:55:21 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	init_time(t_p *p)
{
	if (gettimeofday(&p->time.current, NULL) == -1)
	{
		printf("error: gettimeofday: fatal\n");
		close_window(p);
		exit(EXIT_FAILURE);
	}
	p->time.old = p->time.current;
}

void	init_textures(t_p *p)
{
	p->textures.no_path = NULL;
	p->textures.so_path = NULL;
	p->textures.we_path = NULL;
	p->textures.ea_path = NULL;
	p->textures.no_img.img.img_ptr = NULL;
	p->textures.so_img.img.img_ptr = NULL;
	p->textures.ea_img.img.img_ptr = NULL;
	p->textures.we_img.img.img_ptr = NULL;
	p->textures.floor_color = (unsigned int)-1;
	p->textures.ceiling_color = (unsigned int)-1;
}

t_p	*init_parameters(void)
{
	t_p	*p;

	p = calloc(1, sizeof(*p));
	if (!p)
	{
		printf("error: malloc\n");
		return (NULL);
	}
	p->need_rendering = true;
	p->player.pos.x = 0;
	p->player.pos.y = 0;
	p->player.dir.x = 0;
	p->player.dir.y = 0;
	p->player.plane.x = 0;
	p->player.plane.y = 0;
	p->mlx_connection = NULL;
	p->mlx_window = NULL;
	p->map.map_height = 0;
	p->map.map_width = 0;
	p->map.map = NULL;
	p->map.map = NULL;
	init_textures(p);
	init_time(p);
	return (p);
}
