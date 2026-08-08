/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mayu0115 <mayu0115@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 10:51:13 by mayu0115          #+#    #+#             */
/*   Updated: 2025/06/26 21:05:48 by mayu0115         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	initialize_data(t_table *table, int argc, char **argv)
{
	if (init_table(table, argc, argv) != 0)
		return (exit_with_error(ERR_ARG_VALUE));
	table->start_time = get_time();
	if (init_philos(table) != 0)
	{
		destroy_table(table);
		return (-1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_table	table;

	if (argc < 5 || argc > 6)
		return (exit_with_error(ERR_ARG_COUNT));
	memset(&table, 0, sizeof(t_table));
	if (initialize_data(&table, argc, argv) != 0)
		return (1);
	printf("---- Simulation starting ----\n");
	if (start_simulation(&table) != 0)
	{
		destroy_table(&table);
		return (1);
	}
	printf("---- Simulation finished ----\n");
	destroy_table(&table);
	return (0);
}
