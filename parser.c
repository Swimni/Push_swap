/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguinot- <nguinot-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 15:53:45 by nguinot-          #+#    #+#             */
/*   Updated: 2025/07/10 16:40:56 by nguinot-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	parse_args(t_node **a, char **argv)
{
	int		i;
	char	**split;
	int		j;
	int		value;

	i = 0;
	while (argv[i])
	{
		split = safe_split(argv[i], ' ');
		if (!split)
			exit_error(a, NULL, NULL);
		j = 0;
		while (split[j])
		{
			if (!is_valid_number(split[j]))
				exit_error(a, NULL, NULL);
			value = ft_atoi_safe(split[j], a);
			if (has_duplicate(*a, value))
				exit_error(a, NULL, NULL);
			append_node(a, create_node(value));
			j++;
		}
		free_split(split);
		i++;
	}
}
