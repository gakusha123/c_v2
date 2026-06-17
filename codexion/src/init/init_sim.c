/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_sim.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: btheveny <btheveny@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/16 16:42:32 by btheveny          #+#    #+#             */
/*   Updated: 2026/06/17 16:07:31 by btheveny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void clean_dongles(t_sim *sim, int count)
{
	while (count > 0)
	{
		count--;
		pthread_mutex_destroy(&sim->dongles[count].mutex);
	}
}

int init_dongles(t_sim *sim)
{
	int i;

	i = 0;

	if (!sim->dongles)
		return (1);
	while(i < sim->config.number_of_coders)
	{
		sim->dongles[i].id = i;
		sim->dongles[i].owner_id = -1;
		sim->dongles[i].available_at = 0;
		if(pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
		{
			clean_dongles(sim, i);
			return (1);
		}
		//TODO cond
		//TODO queue
		i++;
	}
	return (0);

}
/*struct s_dongle
{
	int				id;
	int				owner_id;
	long			available_at;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_heap			queue;
};*/

int init_coder(t_sim *sim)
{
	int i;

	i = 0;
	if (!sim->coders)
		return (1);
	while (i < sim->config.number_of_coders)
	{
		sim->coders[i].id = i;
		//TODO : tout le reste
		i++;
	}

}



/*
struct s_coder
{
	int				id;
	pthread_t		thread;
	t_sim			*sim;
	t_dongle		*left;
	t_dongle		*right;
	long			last_compile_start;
	int				compile_count;
	pthread_mutex_t	state_mutex;
	pthread_cond_t	cond;
	int				granted;
};
*/



int	init_sim(t_sim *sim, t_config *parsed_config)
{
	sim->config = *parsed_config;
	sim->start_time = 0;
	sim->stop = 0;
	sim->request_seq = 0;
	sim->coders = NULL;
	sim->dongles = NULL;
	sim->coders = malloc(sim->config.number_of_coders * sizeof(t_coder));
	if (!sim->coders)
	{
		return (1);
	}
	sim->dongles = malloc(sim->config.number_of_coders * sizeof(t_dongle));
	if (!sim->dongles)
	{
		free (sim->coders);
		return (1);
	}
	init_coders(sim);
	init_dongles(sim);
	return (0);
}

/*struct s_config
{
	int			number_of_coders;
	long		time_to_burnout;
	long		time_to_compile;
	long		time_to_debug;
	long		time_to_refactor;
	int			number_of_compiles_required;
	long		dongle_cooldown;
	t_scheduler	scheduler;
};*/

/*
struct s_sim
{
	t_config		config;
	long			start_time;
	int				stop;
	long			request_seq;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	request_mutex;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_t		monitor_thread;
};


*/
