/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguinot- <nguinot-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 16:17:09 by nguinot-          #+#    #+#             */
/*   Updated: 2025/07/10 17:30:56 by nguinot-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	exit_error(t_node **a, t_node **b, char *line)
{
	char	**split;

	split = get_last_split(NULL);
	if (split)
		free_split(split);
	if (line)
		free(line);
	if (a && *a)
		free_stack(a);
	if (b && *b)
		free_stack(b);
	get_next_line(-1);
	write(2, "Error\n", 6);
	exit(EXIT_FAILURE);
}

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
	get_last_split((char **)1);
}

int	abs(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}

void	free_stack(t_node **stack)
{
	t_node	*tmp;

	while (*stack)
	{
		tmp = *stack;
		*stack = (*stack)->next;
		free(tmp);
	}
	*stack = NULL;
}

char	**safe_split(char *s, char c)
{
	char	**split;

	split = ft_split(s, c);
	if (!split)
		return (NULL);
	get_last_split(split);
	return (split);
}
