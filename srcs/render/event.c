/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arouland <arouland@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 15:14:30 by hbrunet           #+#    #+#             */
/*   Updated: 2026/06/18 11:36:31 by arouland         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

bool	is_command(int keysym)
{
	if (keysym == W
		|| keysym == S
		|| keysym == A
		|| keysym == D
		|| keysym == LEFT
		|| keysym == RIGHT)
		return (true);
	return (false);
}

int	handle_keydown(int keysym, t_p *p)
{
	printf("Keycode pressé = %d\n", keysym);
	if (keysym == XK_Escape)
		close_window(p);
	if (keysym == W)
		p->player.move.forward = true;
	else if (keysym == S)
		p->player.move.backward = true;
	else if (keysym == A)
		p->player.move.left = true;
	else if (keysym == D)
		p->player.move.right = true;
	else if (keysym == LEFT)
		p->player.move.rotate_left = true;
	else if (keysym == RIGHT)
		p->player.move.rotate_right = true;
	return (0);
}

int	handle_keyup(int keysym, t_p *p)
{
	if (keysym == W)
		p->player.move.forward = false;
	else if (keysym == S)
		p->player.move.backward = false;
	else if (keysym == A)
		p->player.move.left = false;
	else if (keysym == D)
		p->player.move.right = false;
	else if (keysym == LEFT)
		p->player.move.rotate_left = false;
	else if (keysym == RIGHT)
		p->player.move.rotate_right = false;
	return (0);
}
