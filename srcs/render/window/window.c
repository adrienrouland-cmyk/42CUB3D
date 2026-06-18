/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 13:37:35 by hbrunet           #+#    #+#             */
/*   Updated: 2026/06/01 16:31:53 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d.h"

void	put_pixel_to_image(t_image *img, int x, int y, int color)
{
	char	*dst;
	int		memory_offset;

	memory_offset = (y * img->line_length + x * (img->bpp / 8));
	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dst = img->addr + memory_offset;
	*(unsigned int *)dst = color;
}

int	check_load_images(t_p *p)
{
	p->textures.no_img.img.img_ptr = mlx_xpm_file_to_image(
			p->mlx_connection, p->textures.no_path,
			&p->textures.no_img.width, &p->textures.no_img.height);
	p->textures.so_img.img.img_ptr = mlx_xpm_file_to_image(
			p->mlx_connection, p->textures.so_path,
			&p->textures.so_img.width, &p->textures.so_img.height);
	p->textures.ea_img.img.img_ptr = mlx_xpm_file_to_image(
			p->mlx_connection, p->textures.ea_path,
			&p->textures.ea_img.width, &p->textures.ea_img.height);
	p->textures.we_img.img.img_ptr = mlx_xpm_file_to_image(
			p->mlx_connection, p->textures.we_path,
			&p->textures.we_img.width, &p->textures.we_img.height);
	if (!p->textures.no_img.img.img_ptr || !p->textures.so_img.img.img_ptr
		|| !p->textures.ea_img.img.img_ptr || !p->textures.we_img.img.img_ptr)
		return (1);
	return (0);
}

void	init_window(t_p *p)
{
	p->mlx_connection = mlx_init();
	if (check_load_images(p) == 1)
		exit_error(p, "XPM to image failed");
	p->mlx_window = mlx_new_window(
			p->mlx_connection, WIDTH, HEIGHT, "Stuck in the matrix");
	p->img = malloc(sizeof(*p->img));
	if (!p->img)
	{
		ft_print_error("error: malloc\n");
		mlx_destroy_window(p->mlx_connection, p->mlx_window);
		mlx_destroy_display(p->mlx_connection);
		free(p->mlx_connection);
		free(p);
		exit(EXIT_FAILURE);
	}
	p->img->img_ptr = mlx_new_image(p->mlx_connection, WIDTH, HEIGHT);
	p->img->addr = mlx_get_data_addr(
			p->img->img_ptr, &p->img->bpp,
			&p->img->line_length, &p->img->endian);
}

void	close_window(t_p *p)
{
	int	i;

	mlx_destroy_image(p->mlx_connection, p->img->img_ptr);
	free_textures_ptr(p);
	free_textures_path(p);
	mlx_destroy_window(p->mlx_connection, p->mlx_window);
	mlx_destroy_display(p->mlx_connection);
	free(p->mlx_connection);
	free(p->img);
	i = 0;
	while (i < p->map.map_height)
	{
		free(p->map.map[i]);
		i++;
	}
	free(p->map.map);
	free(p);
	exit(EXIT_SUCCESS);
}
