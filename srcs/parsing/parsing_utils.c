/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 15:27:07 by arouland          #+#    #+#             */
/*   Updated: 2026/06/01 12:57:09 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	free_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

void	free_partial_tab(char **tab, int count)
{
	int	i;

	i = 0;
	while (tab[i] && i < count)
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

char	*extract_path(char *line, int gap)
{
	char	*ptr;
	char	*path;
	char	*tmp;

	ptr = line + gap;
	while (*ptr == ' ' || *ptr == '\t')
		ptr++;
	tmp = ft_strtrim(ptr, " \t\n");
	if (!tmp || *tmp == '\0')
		return (free(tmp), NULL);
	path = ft_strdup(tmp);
	free(tmp);
	return (path);
}

char	*ft_trim_space(char *line)
{
	int	i;

	if (line == NULL)
		return (NULL);
	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	return (line + i);
}

int	rgb_to_int(t_p *p, char *rgb_str, char *line)
{
	int		r;
	int		g;
	int		b;
	char	**tab;

	if (!rgb_str)
		exit_error(p, "Missing color value");
	tab = ft_split(rgb_str, ',');
	free(rgb_str);
	if (!tab || !tab[0] || !tab[1] || !tab[2] || tab[3])
	{
		free_tab(tab);
		free(line);
		exit_error(p, "Color must be RGB format");
	}
	r = ft_atoi(tab[0]);
	g = ft_atoi(tab[1]);
	b = ft_atoi(tab[2]);
	free_tab(tab);
	if (r < 0 || r > 255 || g < 0 || b < 0 || g > 255 || b > 255)
	{
		free(line);
		exit_error(p, "Color value out of range");
	}
	return (r << 16 | g << 8 | b);
}
