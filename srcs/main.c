/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbrunet <hbrunet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 12:59:17 by arouland          #+#    #+#             */
/*   Updated: 2026/06/01 10:56:34 by hbrunet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	check_text(t_p *p)
{
	mlx_put_image_to_window(p->mlx_connection,
		p->mlx_window, p->textures.no_img.img.img_ptr, 0, 0);
	mlx_put_image_to_window(p->mlx_connection,
		p->mlx_window, p->textures.so_img.img.img_ptr, 65, 0);
	mlx_put_image_to_window(p->mlx_connection,
		p->mlx_window, p->textures.ea_img.img.img_ptr, 130, 0);
	mlx_put_image_to_window(p->mlx_connection,
		p->mlx_window, p->textures.we_img.img.img_ptr, 196, 0);
}

int	game_loop(t_p *p)
{
	double			frame_time;

	if (!p || !p->img || !p->mlx_connection || !p->mlx_window)
		return (1);
	if (gettimeofday(&p->time.current, NULL) == -1)
	{
		ft_print_error("error: gettimeofday: fatal\n");
		close_window(p);
		exit(EXIT_FAILURE);
	}
	frame_time = (double)(p->time.current.tv_sec - p->time.old.tv_sec)
		+ (double)(p->time.current.tv_usec - p->time.old.tv_usec) / 1000000.0;
	p->time.old = p->time.current;
	p->move_speed = frame_time * MOVE_SPEED_FACTOR;
	p->rot_speed = frame_time * ROTATE_SPEED_FACTOR;
	if (p->need_rendering)
	{
		ft_bzero(p->img->addr, WIDTH * HEIGHT * 4);
		perform_raycasting(p);
		mlx_put_image_to_window(p->mlx_connection,
			p->mlx_window, p->img->img_ptr, 0, 0);
	}
	p->need_rendering = move_player(p);
	return (0);
}

int	main(int argc, char **argv)
{
	t_p	*p;

	if (argc != 2)
		return (write(2, "Wrong number of arguments\n", 26), 1);
	p = init_parameters();
	if (!p)
		return (1);
	ft_parsing(argv, p);
	init_window(p);
	extract_text_addr(p);
	mlx_hook(p->mlx_window, ON_KEYDOWN, 1L << 0, (void *)handle_keydown, p);
	mlx_hook(p->mlx_window, ON_KEYUP, 1L << 1, (void *)handle_keyup, p);
	mlx_hook(p->mlx_window, ON_DESTROY, 0L, (void *)close_window, p);
	mlx_loop_hook(p->mlx_connection, (void *)game_loop, p);
	mlx_loop(p->mlx_connection);
	close_window(p);
	return (0);
}
