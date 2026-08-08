/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayu0115 <mayu0115@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 10:49:25 by mayu0115          #+#    #+#             */
/*   Updated: 2025/06/26 21:33:14 by mayu0115         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# define ERR_ARG_COUNT "Error: Invalid number of arguments.\n"
# define ERR_ARG_VALUE "Error: Arguments must be positive integers.\n"
# define ERR_MALLOC "Error: Memory allocation failed.\n"
# define ERR_MUTEX "Error: Mutex initialization failed.\n"

struct	s_philo;

typedef struct s_table
{
	int				philo_num;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat_count;
	long			start_time;
	int				is_dead;
	struct s_philo	*philos;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	death_mutex;
}					t_table;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	int				left_fork_id;
	int				right_fork_id;
	long			last_eat_time;
	int				eat_count;
	t_table			*table;
	pthread_mutex_t	meal_mutex;
}					t_philo;

// actions.c
void				*philo_routine(void *arg);

// destroy.c
void				destroy_table(t_table *table);

// init.c
int					init_table(t_table *table, int argc, char **argv);
int					init_philos(t_table *table);

// philo.c
void				*philo_routine(void *arg);

// monitor.c
int					simulation_finished(t_table *table);
void				monitor_simulation(t_table *table);

// simulation.c
int					start_simulation(t_table *table);

// utils_lib.c
long				ft_atoi(const char *str);
int					exit_with_error(const char *message);

// utils_philo.c
long				get_time(void);
void				print_status(t_table *table, int philo_id,
						const char *message);
void				precise_sleep(long time_to_wait_ms, t_table *table);

#endif