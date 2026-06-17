/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: btheveny <btheveny@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 11:28:52 by btheveny          #+#    #+#             */
/*   Updated: 2026/06/16 16:34:36 by btheveny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include <stdio.h>
# include <string.h>
# include <pthread.h>
# include <sys/time.h>

# include "parser.h"
# include "utils.h"

typedef enum e_scheduler
{
	SCHEDULER_FIFO,
	SCHEDULER_EDF
}	t_scheduler;

typedef struct s_config	t_config;
typedef struct s_request	t_request;
typedef struct s_heap	t_heap;
typedef struct s_dongle	t_dongle;
typedef struct s_coder	t_coder;
typedef struct s_sim	t_sim;

struct s_config
{
	int			number_of_coders;
	long		time_to_burnout;
	long		time_to_compile;
	long		time_to_debug;
	long		time_to_refactor;
	int			number_of_compiles_required;
	long		dongle_cooldown;
	t_scheduler	scheduler;
};

struct s_request
{
	int		coder_id;
	long	arrival_seq;
	long	deadline;
	int		granted;
	int		cancelled;
};

struct s_heap
{
	t_request	**items;
	int			size;
	int			capacity;
	t_scheduler	scheduler;
};

struct s_dongle
{
	int				id;
	int				owner_id;
	long			available_at;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_heap			queue;
};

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

#endif
