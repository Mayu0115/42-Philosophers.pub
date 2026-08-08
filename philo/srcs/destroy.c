/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayu0115 <mayu0115@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 11:07:49 by mayu0115          #+#    #+#             */
/*   Updated: 2025/06/12 00:03:49 by mayu0115         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	destroy_table(t_table *table)
{
	int	i;
	int	j;

	if (table->forks)
	{
		i = 0;
		while (i < table->philo_num)
		{
			pthread_mutex_destroy(&table->forks[i]);
			i++;
		}
		free(table->forks);
	}
	if (table->philos)
	{
		j = 0;
		while (j < table->philo_num)
		{
			pthread_mutex_destroy(&table->philos[j].meal_mutex);
			j++;
		}
		free(table->philos);
	}
	pthread_mutex_destroy(&table->print_mutex);
	pthread_mutex_destroy(&table->death_mutex);
}
