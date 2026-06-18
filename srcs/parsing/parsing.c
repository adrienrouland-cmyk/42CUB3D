/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 14:46:51 by arouland          #+#    #+#             */
/*   Updated: 2026/06/01 14:39:52 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	check_assign_file_name(t_p **p, char *filename)
{
	if (ft_strlen(filename) < 5
		|| ft_strncmp(filename + ft_strlen(filename) - 4, ".cub", 4) != 0
		|| filename[ft_strlen(filename) - 5] == '/')
		exit_error(*p, "Incorrect filename");
	(*p)->map.map_filename = filename;
}

void	parse_line(t_p *p, char *line, int fd, t_list **linked_map)
{
	char	*trimmed;

	trimmed = ft_trim_space(line);
	if (is_config_line(trimmed) == 1 && !*linked_map)
	{
		extract_config(p, trimmed, line);
		free(line);
	}
	else if (is_map_line(line) && is_p_configurated(p))
		add_map_line(p, linked_map, line);
	else
	{
		close(fd);
		if (is_config_line(trimmed) && *linked_map)
			parse_exit_error(p, line, linked_map,
				"Configuration found after map start");
		else if (is_map_line(line) && !is_p_configurated(p))
			parse_exit_error(p, line, linked_map,
				"Invalid or missing line in the .cub file");
		else if (is_incorrect_map_line(trimmed))
			parse_exit_error(p, line, linked_map, "Incorrect line");
	}
}

void	boucle_reader_parser(t_p *p, t_list **linked_map, int fd)
{
	char	*line;
	int		map_finished;

	map_finished = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (is_empty_line(line))
		{
			if (*linked_map)
				map_finished = 1;
			free(line);
			continue ;
		}
		if (map_finished == 1)
		{
			free(line);
			close(fd);
			ft_lstclear(linked_map, free);
			exit_error(p, "Empty line inside or after the map");
		}
		parse_line(p, line, fd, linked_map);
	}
}

int	file_reader_parser(t_p *p)
{
	int			fd;
	t_list		*linked_map;

	linked_map = NULL;
	fd = open(p->map.map_filename, O_RDONLY);
	if (fd == -1)
		return (1);
	boucle_reader_parser(p, &linked_map, fd);
	close(fd);
	if (!linked_map)
		exit_error(p, "Incorrect configuration file");
	if (is_p_configurated(p) == 0)
		exit_error(p, "Incomplete configuration");
	p->map.map = lst_to_map(linked_map);
	ft_lstclear(&linked_map, free);
	return (0);
}

void	ft_parsing(char **argv, t_p *p)
{
	check_assign_file_name(&p, argv[1]);
	if (file_reader_parser(p))
		exit_error(p, "File error");
	check_map_valid(p);
}
