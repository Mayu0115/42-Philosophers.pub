/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayu0115 <mayu0115@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 23:36:56 by mayu0115          #+#    #+#             */
/*   Updated: 2025/06/23 14:32:51 by mayu0115         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	create_philo_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->philo_num)
	{
		if (pthread_create(&table->philos[i].thread, NULL, &philo_routine,
				&table->philos[i]) != 0)
			return (1);
		i += 2;
	}
	usleep(50);
	i = 1;
	while (i < table->philo_num)
	{
		if (pthread_create(&table->philos[i].thread, NULL, &philo_routine,
				&table->philos[i]) != 0)
			return (1);
		i += 2;
	}
	return (0);
}

int	start_simulation(t_table *table)
{
	int	i;

	if (create_philo_threads(table) != 0)
		return (1);
	monitor_simulation(table);
	i = 0;
	while (i < table->philo_num)
	{
		pthread_join(table->philos[i].thread, NULL);
		i++;
	}
	return (0);
}
