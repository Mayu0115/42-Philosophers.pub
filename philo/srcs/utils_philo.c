/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_philo.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayu0115 <mayu0115@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 12:03:02 by mayu0115          #+#    #+#             */
/*   Updated: 2025/06/13 14:44:18 by mayu0115         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
		return (-1);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	print_status(t_table *table, int philo_id, const char *message)
{
	long	timestamp_in_ms;
	int		sim_has_ended;

	pthread_mutex_lock(&table->death_mutex);
	sim_has_ended = table->is_dead;
	pthread_mutex_unlock(&table->death_mutex);
	if (sim_has_ended)
		return ;
	pthread_mutex_lock(&table->print_mutex);
	timestamp_in_ms = get_time() - table->start_time;
	printf("%ld %d %s\n", timestamp_in_ms, philo_id, message);
	pthread_mutex_unlock(&table->print_mutex);
}

void	precise_sleep(long time_to_wait_ms, t_table *table)
{
	long	start_time;

	start_time = get_time();
	while (get_time() - start_time < time_to_wait_ms)
	{
		if (simulation_finished(table))
			break ;
		usleep(100);
	}
}
