/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgjoka <jgjoka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 18:10:36 by jgjoka            #+#    #+#             */
/*   Updated: 2025/12/09 18:55:56 by jgjoka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	execute_strategy(t_stack *a, t_stack *b, t_config *config)
{
	if (config->strategy == STRATEGY_SIMPLE)
		sort_simple(a, b, &config->op_count);
	else if (config->strategy == STRATEGY_MEDIUM)
		sort_medium(a, b, &config->op_count);
	else if (config->strategy == STRATEGY_COMPLEX)
		sort_complex(a, b, &config->op_count);
	else
		sort_adaptive(a, b, config);
}

int	main(int argc, char **argv)
{
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_config	config;

	if (argc < 2)
		return (0);
	stack_a = create_stack(argc - 1);
	stack_b = create_stack(argc - 1);
	if (!stack_a || !stack_b)
		free_and_error(stack_a, stack_b);
	init_op_counter(&config.op_count);
	if (!parse_arguments(argc, argv, stack_a, &config))
		free_and_error(stack_a, stack_b);
	if (is_sorted(stack_a))
	{
		free_both_stacks(stack_a, stack_b);
		return (0);
	}
	config.disorder = compute_disorder(stack_a);
	execute_strategy(stack_a, stack_b, &config);
	if (config.benchmark_mode)
		print_benchmark(&config);
	free_both_stacks(stack_a, stack_b);
	return (0);
}