/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_output.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgjoka <jgjoka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 17:30:37 by jgjoka            #+#    #+#             */
/*   Updated: 2025/12/09 18:58:48 by jgjoka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_op_counter(t_op_count *ops)
{
	ops->sa = 0;
	ops->sb = 0;
	ops->ss = 0;
	ops->pa = 0;
	ops->pb = 0;
	ops->ra = 0;
	ops->rb = 0;
	ops->rr = 0;
	ops->rra = 0;
	ops->rrb = 0;
	ops->rrr = 0;
	ops->total = 0;
}

static void	print_number(int n)
{
	char	c;

	if (n >= 10)
		print_number(n / 10);
	c = (n % 10) + '0';
	write(2, &c, 1);
}

static void	print_disorder(double disorder)
{
	int	percentage;
	int	decimal;

	percentage = (int)(disorder * 100);
	decimal = (int)((disorder * 10000)) % 100;
	write(2, "[bench] disorder: ", 18);
	print_number(percentage);
	write(2, ".", 1);
	if (decimal < 10)
		write(2, "0", 1);
	print_number(decimal);
	write(2, "%\n", 2);
}

char	*get_strategy_name(t_strategy strategy)
{
	if (strategy == STRATEGY_SIMPLE)
		return ("Simple");
	if (strategy == STRATEGY_MEDIUM)
		return ("Medium");
	if (strategy == STRATEGY_COMPLEX)
		return ("Complex");
	return ("Adaptive");
}

char	*get_complexity_class(t_strategy strategy)
{
	if (strategy == STRATEGY_SIMPLE)
		return ("O(n²)");
	if (strategy == STRATEGY_MEDIUM)
		return ("O(n√n)");
	if (strategy == STRATEGY_COMPLEX)
		return ("O(n log n)");
	return ("Adaptive");
}

static void	print_ops(t_op_count *ops)
{
	write(2, "[bench] sa: ", 12);
	print_number(ops->sa);
	write(2, " sb: ", 5);
	print_number(ops->sb);
	write(2, " ss: ", 5);
	print_number(ops->ss);
	write(2, " pa: ", 5);
	print_number(ops->pa);
	write(2, " pb: ", 5);
	print_number(ops->pb);
	write(2, "\n[bench] ra: ", 13);
	print_number(ops->ra);
	write(2, " rb: ", 5);
	print_number(ops->rb);
	write(2, " rr: ", 5);
	print_number(ops->rr);
	write(2, " rra: ", 6);
	print_number(ops->rra);
	write(2, " rrb: ", 6);
	print_number(ops->rrb);
	write(2, " rrr: ", 6);
	print_number(ops->rrr);
	write(2, "\n", 1);
}

void	print_benchmark(t_config *config)
{
	print_disorder(config->disorder);
	write(2, "[bench] strategy: ", 18);
	write(2, get_strategy_name(config->strategy), 
		ft_strlen(get_strategy_name(config->strategy)));
	write(2, " / ", 3);
	write(2, get_complexity_class(config->strategy), 
		ft_strlen(get_complexity_class(config->strategy)));
	write(2, "\n[bench] total_ops: ", 20);
	print_number(config->op_count.total);
	write(2, "\n", 1);
	print_ops(&config->op_count);
}
