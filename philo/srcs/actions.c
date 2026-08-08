/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayu0115 <mayu0115@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 23:35:14 by mayu0115          #+#    #+#             */
/*   Updated: 2025/08/02 18:17:56 by mayu0115         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	determine_fork_order(t_philo *philo, pthread_mutex_t **first,
		pthread_mutex_t **second)
{
	if (philo->left_fork_id < philo->right_fork_id)
	{
		*first = &philo->table->forks[philo->left_fork_id];
		*second = &philo->table->forks[philo->right_fork_id];
	}
	else
	{
		*first = &philo->table->forks[philo->right_fork_id];
		*second = &philo->table->forks[philo->left_fork_id];
	}
}

static void	have_meal(t_philo *philo)
{
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;

	determine_fork_order(philo, &first_fork, &second_fork);
	pthread_mutex_lock(first_fork);
	print_status(philo->table, philo->id, "has taken a fork");
	pthread_mutex_lock(second_fork);
	print_status(philo->table, philo->id, "has taken a fork");
	pthread_mutex_lock(&philo->meal_mutex);
	print_status(philo->table, philo->id, "is eating");
	philo->last_eat_time = get_time();
	philo->eat_count++;
	pthread_mutex_unlock(&philo->meal_mutex);
	precise_sleep(philo->table->time_to_eat, philo->table);
	pthread_mutex_unlock(second_fork);
	pthread_mutex_unlock(first_fork);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;
	t_table	*table;

	philo = (t_philo *)arg;
	table = philo->table;
	if (table->philo_num == 1)
	{
		pthread_mutex_lock(&table->forks[philo->left_fork_id]);
		print_status(table, philo->id, "has taken a fork");
		pthread_mutex_unlock(&table->forks[philo->left_fork_id]);
		precise_sleep(table->time_to_die + 1, table);
		return (NULL);
	}
	while (simulation_finished(table) == 0)
	{
		print_status(table, philo->id, "is thinking");
		have_meal(philo);
		if (simulation_finished(table))
			break ;
		print_status(table, philo->id, "is sleeping");
		precise_sleep(table->time_to_sleep, table);
		if (simulation_finished(table))
			break ;
	}
	return (NULL);
}
