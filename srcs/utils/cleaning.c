/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaning.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 14:50:29 by arouland          #+#    #+#             */
/*   Updated: 2026/06/01 11:45:24 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	free_map(char **map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

void	free_textures_path(t_p *p)
{
	if (p->textures.no_path)
		free(p->textures.no_path);
	if (p->textures.so_path)
		free(p->textures.so_path);
	if (p->textures.ea_path)
		free(p->textures.ea_path);
	if (p->textures.we_path)
		free(p->textures.we_path);
}

void	free_textures_ptr(t_p *p)
{
	if (p->textures.no_img.img.img_ptr)
		mlx_destroy_image(p->mlx_connection, p->textures.no_img.img.img_ptr);
	if (p->textures.so_img.img.img_ptr)
		mlx_destroy_image(p->mlx_connection, p->textures.so_img.img.img_ptr);
	if (p->textures.we_img.img.img_ptr)
		mlx_destroy_image(p->mlx_connection, p->textures.we_img.img.img_ptr);
	if (p->textures.ea_img.img.img_ptr)
		mlx_destroy_image(p->mlx_connection, p->textures.ea_img.img.img_ptr);
}

void	free_all(t_p *p)
{
	if (p->map.map)
		free_map(p->map.map);
	if (p->mlx_window)
		mlx_destroy_window(p->mlx_connection, p->mlx_window);
	if (p->mlx_connection)
	{
		mlx_destroy_display(p->mlx_connection);
		free(p->mlx_connection);
	}
	free(p);
}

void	exit_error(t_p *p, char *error)
{
	if (error)
	{
		ft_print_error("Error: ");
		ft_print_error(error);
		ft_print_error("\n");
	}
	else
		ft_print_error("Error\n");
	if (p->img)
		free(p->img);
	free_textures_path(p);
	free_textures_ptr(p);
	free_all(p);
	exit(1);
}
