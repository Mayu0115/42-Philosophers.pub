/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayu0115 <mayu0115@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 11:31:38 by mayu0115          #+#    #+#             */
/*   Updated: 2025/06/23 11:06:32 by mayu0115         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_args(t_table *table, int argc, char **argv)
{
	table->philo_num = ft_atoi(argv[1]);
	table->time_to_die = ft_atoi(argv[2]);
	table->time_to_eat = ft_atoi(argv[3]);
	table->time_to_sleep = ft_atoi(argv[4]);
	if (table->philo_num <= 0 || table->time_to_die <= 0
		|| table->time_to_eat <= 0 || table->time_to_sleep <= 0)
		return (1);
	if (argc == 6)
	{
		table->must_eat_count = ft_atoi(argv[5]);
		if (table->must_eat_count <= 0)
			return (1);
	}
	else
		table->must_eat_count = -1;
	table->is_dead = 0;
	return (0);
}

static int	init_resources(t_table *table)
{
	int	i;

	table->philos = malloc(sizeof(t_philo) * table->philo_num);
	table->forks = malloc(sizeof(pthread_mutex_t) * table->philo_num);
	if (!table->philos || !table->forks)
		return (exit_with_error(ERR_MALLOC));
	if (pthread_mutex_init(&table->print_mutex, NULL) != 0)
		return (exit_with_error(ERR_MUTEX));
	if (pthread_mutex_init(&table->death_mutex, NULL) != 0)
		return (exit_with_error(ERR_MUTEX));
	i = -1;
	while (++i < table->philo_num)
	{
		if (pthread_mutex_init(&table->forks[i], NULL) != 0)
			return (exit_with_error(ERR_MUTEX));
	}
	return (0);
}

int	init_table(t_table *table, int argc, char **argv)
{
	if (init_args(table, argc, argv) != 0)
		return (1);
	if (init_resources(table) != 0)
		return (1);
	return (0);
}

int	init_philos(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->philo_num)
	{
		table->philos[i].id = i + 1;
		table->philos[i].eat_count = 0;
		table->philos[i].left_fork_id = i;
		table->philos[i].right_fork_id = (i + 1) % table->philo_num;
		table->philos[i].table = table;
		table->philos[i].last_eat_time = table->start_time;
		pthread_mutex_init(&table->philos[i].meal_mutex, NULL);
		i++;
	}
	return (0);
}
