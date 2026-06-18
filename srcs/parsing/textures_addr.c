/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_addr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 12:20:51 by hbrunet           #+#    #+#             */
/*   Updated: 2026/04/24 14:27:43 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	extract_text_addr(t_p *p)
{
	p->textures.ea_img.img.addr = mlx_get_data_addr(
			p->textures.ea_img.img.img_ptr,
			&p->textures.ea_img.img.bpp,
			&p->textures.ea_img.img.line_length,
			&p->textures.ea_img.img.endian);
	p->textures.we_img.img.addr = mlx_get_data_addr(
			p->textures.we_img.img.img_ptr,
			&p->textures.we_img.img.bpp,
			&p->textures.we_img.img.line_length,
			&p->textures.we_img.img.endian);
	p->textures.no_img.img.addr = mlx_get_data_addr(
			p->textures.no_img.img.img_ptr,
			&p->textures.no_img.img.bpp,
			&p->textures.no_img.img.line_length,
			&p->textures.no_img.img.endian);
	p->textures.so_img.img.addr = mlx_get_data_addr(
			p->textures.so_img.img.img_ptr,
			&p->textures.so_img.img.bpp,
			&p->textures.so_img.img.line_length,
			&p->textures.so_img.img.endian);
}
