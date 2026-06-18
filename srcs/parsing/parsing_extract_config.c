/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_extract_config.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 20:02:54 by arouland          #+#    #+#             */
/*   Updated: 2026/06/01 14:41:54 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	extract_color_config(t_p *p, char *trimmed, char *line)
{
	char	*color_char;

	color_char = extract_path(trimmed, 1);
	if (ft_strncmp("F ", trimmed, 2) == 0)
	{
		if (p->textures.floor_color != (unsigned int)-1)
		{
			free(line);
			free_and_exit_error(color_char, p, "Floor color is defined twice");
		}
		p->textures.floor_color = rgb_to_int(p, color_char, line);
	}
	else if (ft_strncmp("C ", trimmed, 2) == 0)
	{
		if (p->textures.ceiling_color != (unsigned int)-1)
		{
			free(line);
			free_and_exit_error(color_char, p,
				"Ceiling color is defined twice");
		}
		p->textures.ceiling_color = rgb_to_int(p, color_char, line);
	}
}

void	extract_walls_config(t_p *p, char *trimmed, char *line)
{
	if (ft_strncmp("NO ", trimmed, 3) == 0)
	{
		if (p->textures.no_path)
			free_and_exit_error(line, p, "NO is defined twice");
		p->textures.no_path = extract_path(trimmed, 2);
	}
	else if (ft_strncmp("SO ", trimmed, 3) == 0)
	{
		if (p->textures.so_path)
			free_and_exit_error(line, p, "SO is defined twice");
		p->textures.so_path = extract_path(trimmed, 2);
	}
	else if (ft_strncmp("WE ", trimmed, 3) == 0)
	{
		if (p->textures.we_path)
			free_and_exit_error(line, p, "WE is defined twice");
		p->textures.we_path = extract_path(trimmed, 2);
	}
	else if (ft_strncmp("EA ", trimmed, 3) == 0)
	{
		if (p->textures.ea_path)
			free_and_exit_error(line, p, "EA is defined twice");
		p->textures.ea_path = extract_path(trimmed, 2);
	}
}

void	extract_config(t_p *p, char *trimmed, char *line)
{
	if (ft_strncmp("NO ", trimmed, 3) == 0
		|| ft_strncmp("SO ", trimmed, 3) == 0
		|| ft_strncmp("WE ", trimmed, 3) == 0
		|| ft_strncmp("EA ", trimmed, 3) == 0)
		extract_walls_config(p, trimmed, line);
	else if (ft_strncmp("F ", trimmed, 2) == 0
		|| ft_strncmp("C ", trimmed, 2) == 0)
		extract_color_config(p, trimmed, line);
}
