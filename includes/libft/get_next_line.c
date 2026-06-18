/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 20:18:51 by arouland          #+#    #+#             */
/*   Updated: 2026/04/13 12:36:24 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

char	*make_line(char *temp)
{
	int	i;

	i = 0;
	while (temp[i] && temp[i] != '\n')
		i++;
	if (temp[i] == '\n')
		i++;
	return (ft_substr(temp, 0, i));
}

char	*make_rest(char *temp)
{
	int	i;

	i = 0;
	while (temp[i] && temp[i] != '\n')
		i++;
	if (temp[i] == '\n')
		i++;
	if (!temp[i])
		return (NULL);
	return (ft_substr(temp, i, ft_strlen(temp) - i));
}

char	*accumulate(int fd, char *temp, char *buffer)
{
	char	*res;
	int		nb_read;

	if (!temp)
		temp = ft_strdup("");
	nb_read = 1;
	while (!ft_strchr(temp, '\n'))
	{
		nb_read = read(fd, buffer, 1);
		if (nb_read == -1)
		{
			free(temp);
			temp = NULL;
			return (NULL);
		}
		if (nb_read == 0)
			break ;
		buffer[nb_read] = '\0';
		res = ft_strjoin(temp, buffer);
		free(temp);
		temp = res;
	}
	return (temp);
}

char	*get_next_line(int fd)
{
	static char	*temp;
	char		*buffer;
	char		*line;
	char		*rest;

	if (fd < 0 || 1 <= 0)
		return (free(temp), temp = NULL, NULL);
	buffer = (char *)malloc((1 + 1) * sizeof(char));
	if (!buffer)
		return (NULL);
	temp = accumulate(fd, temp, buffer);
	free(buffer);
	if (!temp || temp[0] == '\0')
		return (free(temp), temp = NULL, NULL);
	line = make_line(temp);
	rest = make_rest(temp);
	free(temp);
	temp = rest;
	return (line);
}

// #include <stdio.h>

// int	main(int argc, char **argv)
// {
// 	(void)argc;
// 	int fd = open(argv[1], O_RDONLY);
// 	printf("fd = %d\n", fd); // si aucun argument -> fd = -1
// 	int i = 1;
// 	char *line = get_next_line(fd);
// 	while (line)
// 	{
// 		if (line)
// 			printf("ligne %d : %s", i, line);
// 		free(line);
// 		line = get_next_line(fd);
// 		i++;
// 	}
// 	free(line);
// }