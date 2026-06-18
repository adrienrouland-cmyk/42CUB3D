/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 15:26:52 by arouland          #+#    #+#             */
/*   Updated: 2026/04/24 14:18:38 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	is_map_line(char *line)
{
	int	i;

	if (!line)
		return (0);
	i = 0;
	while (line[i] && line[i] != '\n')
	{
		if (line[i] != ' ' && line[i] != '0'
			&& line[i] != '1'
			&& line[i] != 'W' && line[i] != 'N'
			&& line[i] != 'E' && line[i] != 'S')
			return (0);
		i++;
	}
	return (1);
}

int	is_p_configurated(t_p *p)
{
	if (!p->textures.no_path
		|| !p->textures.so_path
		|| !p->textures.ea_path
		|| !p->textures.we_path
		|| p->textures.floor_color == (unsigned int)-1
		|| p->textures.ceiling_color == (unsigned int)-1)
		return (0);
	return (1);
}

void	add_map_line(t_p *p, t_list **linked_map, char *line)
{
	t_list	*new_node;

	new_node = ft_lstnew(line);
	if (!new_node)
	{
		free(line);
		ft_lstclear(linked_map, free);
		exit_error(p, "New node failure");
	}
	ft_lstadd_back(linked_map, new_node);
}

int	fill_map(char **res, t_list *lst, t_list *current)
{
	int		i;
	int		j;
	char	*line;

	i = 0;
	while (current)
	{
		res[i] = malloc(sizeof(char) * (get_max_line_len(lst) + 1));
		if (!res[i])
			return (free_partial_tab(res, i), 1);
		j = 0;
		line = (char *)current->content;
		while (line[j] && line[j] != '\n')
		{
			res[i][j] = line[j];
			j++;
		}
		while (j < get_max_line_len(lst))
			res[i][j++] = ' ';
		res[i++][j] = '\0';
		current = current->next;
	}
	return (res[i] = NULL, 0);
}

char	**lst_to_map(t_list *lst)
{
	char	**res;
	t_list	*current;

	res = malloc(sizeof(char *) * (ft_lstsize(lst) + 1));
	if (!res)
	{
		ft_lstclear(&lst, free);
		return (NULL);
	}
	current = lst;
	if (fill_map(res, lst, current) == 1)
		return (NULL);
	return (res);
}
