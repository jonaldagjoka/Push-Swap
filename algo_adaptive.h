/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_adaptive.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgjoka <jgjoka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 17:29:49 by jgjoka            #+#    #+#             */
/*   Updated: 2025/12/09 18:55:17 by jgjoka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ALGO_ADAPTIVE_H
# define ALGO_ADAPTIVE_H
#include "push_swap.h"

void sort_adaptive(t_stack *a, t_stack *b, t_config *config);
void sort_three(t_stack *a,t_op_count *ops);
void sort_five(t_stack *a, t_stack *b, t_op_count *ops);
void nearly_sorted_optimization(t_stack *a,t_stack *b,t_op_count *ops);
#endif
