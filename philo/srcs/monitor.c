/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayu0115 <mayu0115@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 14:20:55 by mayu0115          #+#    #+#             */
/*   Updated: 2025/06/23 14:33:20 by mayu0115         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	simulation_finished(t_table *table)
{
	int	finished;

	pthread_mutex_lock(&table->death_mutex);
	finished = table->is_dead;
	pthread_mutex_unlock(&table->death_mutex);
	return (finished);
}

static int	all_philos_have_eaten(t_table *table)
{
	int	i;
	int	finished_philos;

	if (table->must_eat_count == -1)
		return (0);
	finished_philos = 0;
	i = 0;
	while (i < table->philo_num)
	{
		pthread_mutex_lock(&table->philos[i].meal_mutex);
		if (table->philos[i].eat_count >= table->must_eat_count)
			finished_philos++;
		pthread_mutex_unlock(&table->philos[i].meal_mutex);
		i++;
	}
	if (finished_philos == table->philo_num)
	{
		pthread_mutex_lock(&table->death_mutex);
		table->is_dead = 1;
		pthread_mutex_unlock(&table->death_mutex);
		return (1);
	}
	return (0);
}

static void	record_death(t_philo *philo)
{
	long	timestamp_in_ms;

	pthread_mutex_lock(&philo->table->death_mutex);
	if (philo->table->is_dead == 0)
	{
		philo->table->is_dead = 1;
		timestamp_in_ms = get_time() - philo->table->start_time;
		pthread_mutex_lock(&philo->table->print_mutex);
		printf("%ld %d %s\n", timestamp_in_ms, philo->id, "died");
		pthread_mutex_unlock(&philo->table->print_mutex);
	}
	pthread_mutex_unlock(&philo->table->death_mutex);
}

static int	check_philosophers_state(t_table *table)
{
	int		i;
	long	last_eat_time;

	if (all_philos_have_eaten(table))
		return (1);
	i = 0;
	while (i < table->philo_num)
	{
		pthread_mutex_lock(&table->philos[i].meal_mutex);
		last_eat_time = table->philos[i].last_eat_time;
		pthread_mutex_unlock(&table->philos[i].meal_mutex);
		if (get_time() - last_eat_time > table->time_to_die)
		{
			record_death(&table->philos[i]);
			return (1);
		}
		i++;
	}
	return (0);
}

void	monitor_simulation(t_table *table)
{
	while (1)
	{
		if (check_philosophers_state(table))
			break ;
		usleep(500);
	}
}
