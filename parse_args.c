/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgjoka <jgjoka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 18:33:56 by jgjoka            #+#    #+#             */
/*   Updated: 2025/12/15 19:22:57 by jgjoka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	parse_strategy(char *arg, t_config *config)
{
	if (ft_strlen(arg) < 2 || arg[0] != '-' || arg[1] != '-')
		return (0);
	if (!ft_strcmp(arg, "--simple"))
		config->strategy = STRATEGY_SIMPLE;
	else if (!ft_strcmp(arg, "--medium"))
		config->strategy = STRATEGY_MEDIUM;
	else if (!ft_strcmp(arg, "--complex"))
		config->strategy = STRATEGY_COMPLEX;
	else if (!ft_strcmp(arg, "--adaptive"))
		config->strategy = STRATEGY_ADAPTIVE;
	else if (!ft_strcmp(arg, "--bench"))
		config->benchmark_mode = 1;
	else
		return (0);
	return (1);
}

static int	count_numbers(int argc, char **argv, int *start_idx, t_config *config)
{
	int	i;
	int	count;

	i = 1;
	count = 0;
	config->strategy = STRATEGY_ADAPTIVE;
	config->benchmark_mode = 0;
	while (i < argc)
	{
		if (parse_strategy(argv[i], config))
			i++;
		else
		{
			*start_idx = i;
			count = argc - i;
			break ;
		}
	}
	return (count);
}

int	parse_arguments(int argc, char **argv, t_stack *stack_a, t_config *config)
{
	int	start_idx;
	int	count;
	int	i;

	config->strategy = STRATEGY_ADAPTIVE;
	config->benchmark_mode = 0;
	count = count_numbers(argc, argv, &start_idx, config);
	if (count == 0)
		return (0);
	i = 0;
	while (start_idx < argc)
	{
		if (!is_valid_integer(argv[start_idx]))
			return (0);
		stack_a->array[i] = ft_atoi(argv[start_idx]);
		i++;
		start_idx++;
	}
	stack_a->size = count;
	if (has_duplicates(stack_a->array, stack_a->size))
		return (0);
	return (1);
}