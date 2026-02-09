/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgjoka <jgjoka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 17:29:45 by jgjoka            #+#    #+#             */
/*   Updated: 2025/12/15 19:18:54 by jgjoka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_stack *a, t_op_count *ops)
{
	int	first;
	int	second;
	int	third;

	if (a->size != 3)
		return ;
	first = a->array[0];
	second = a->array[1];
	third = a->array[2];
	if (first > second && second < third && first < third)
		sa(a, ops);
	else if (first > second && second > third)
	{
		sa(a, ops);
		rra(a, ops);
	}
	else if (first > second && second < third && first > third)
		ra(a, ops);
	else if (first < second && second > third && first < third)
	{
		sa(a, ops);
		ra(a, ops);
	}
	else if (first < second && second > third && first > third)
		rra(a, ops);
}

void	sort_five(t_stack *a, t_stack *b, t_op_count *ops)
{
	int	min_pos;

	while (a->size > 3)
	{
		min_pos = find_min_position(a);
		if (min_pos <= a->size / 2)
		{
			while (min_pos > 0)
			{
				ra(a, ops);
				min_pos--;
			}
		}
		else
		{
			while (min_pos < a->size)
			{
				rra(a, ops);
				min_pos++;
			}
		}
		pb(a, b, ops);
	}
	sort_three(a, ops);
	while (b->size > 0)
		pa(a, b, ops);
}

void	nearly_sorted_optimization(t_stack *a, t_stack *b, t_op_count *ops)
{
	int	i;
	int	rotations;

	rotations = 0;
	while (!is_sorted(a) && rotations < a->size)
	{
		i = 0;
		while (i < a->size - 1)
		{
			if (a->array[i] > a->array[i + 1])
			{
				if (i == 0)
					sa(a, ops);
				else
				{
					ra(a, ops);
					rotations++;
				}
				break ;
			}
			i++;
		}
		if (i == a->size - 1)
			ra(a, ops);
	}
	(void)b;
}

void	sort_adaptive(t_stack *a, t_stack *b, t_config *config)
{
	double	disorder;

	disorder = config->disorder;
	if (a->size <= 3)
	{
		sort_three(a, &config->op_count);
		return ;
	}
	if (a->size <= 5)
	{
		sort_five(a, b, &config->op_count);
		return ;
	}
	if (disorder < 0.2)
		nearly_sorted_optimization(a, b, &config->op_count);
	else if (disorder < 0.5)
		sort_medium(a, b, &config->op_count);
	else
		sort_complex(a, b, &config->op_count);
}
