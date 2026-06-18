/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 20:26:06 by arouland          #+#    #+#             */
/*   Updated: 2026/04/27 16:47:15 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	is_empty_line(char *line)
{
	int	i;

	if (!line)
		return (1);
	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (line[i] == '\n' || line[i] == '\0')
		return (1);
	return (0);
}

int	is_config_line(char *trimmed)
{
	if (ft_strncmp("NO ", trimmed, 3) == 0
		|| ft_strncmp("SO ", trimmed, 3) == 0
		|| ft_strncmp("WE ", trimmed, 3) == 0
		|| ft_strncmp("EA ", trimmed, 3) == 0
		|| ft_strncmp("F ", trimmed, 2) == 0
		|| ft_strncmp("C ", trimmed, 2) == 0)
		return (1);
	return (0);
}

int	get_max_line_len(t_list *lst)
{
	int		max_len;
	int		i;
	char	*line;
	t_list	*current;

	max_len = 0;
	current = lst;
	while (current)
	{
		i = 0;
		line = (char *)current->content;
		while (line[i] && line[i] != '\n')
			i++;
		if (i > max_len)
			max_len = i;
		current = current->next;
	}
	return (max_len);
}

void	parse_exit_error(t_p *p, char *line, t_list **linked_map, char *mess)
{
	free(line);
	ft_lstclear(linked_map, free);
	exit_error(p, mess);
}

void	free_and_exit_error(char *to_free, t_p *p, char *error_msg)
{
	free(to_free);
	exit_error(p, error_msg);
}
