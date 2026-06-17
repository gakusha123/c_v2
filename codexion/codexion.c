/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: btheveny <btheveny@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 13:36:00 by btheveny          #+#    #+#             */
/*   Updated: 2026/06/17 11:58:50 by btheveny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int ac, char **av)
{
	t_config	config;
	t_sim		sim;

	if (parser(ac, av, &config) != 0)
		return (1);
	if (init_sim(&sim, &config) != 0)
		return (1);
	clean_sim(&sim);
	return (0);
}
