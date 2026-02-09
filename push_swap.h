/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgjoka <jgjoka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 18:06:12 by jgjoka            #+#    #+#             */
/*   Updated: 2025/12/09 18:56:48 by jgjoka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <unistd.h>
#include <stdlib.h>
#include <limits.h>

typedef enum e_strategy
{
    STRATEGY_SIMPLE,
    STRATEGY_MEDIUM,
    STRATEGY_COMPLEX,
    STRATEGY_ADAPTIVE
}	t_strategy;

typedef struct s_stack
{
    int *array;
    int size;
    int capacity;
    
}t_stack;

typedef struct s_op_count
{
    int sa;
    int sb;
    int ss;
    int pa;
    int pb;
    int ra;
    int rb; 
    int rr;
    int rra;
    int rrb;
    int rrr;
    int total;
}t_op_count;

typedef struct s_config
{
    t_strategy strategy;
    int benchmark_mode;
    double disorder;
    t_op_count op_count;
    
}t_config;

int main(int argc, char **argv);

#include "parse.h"
#include "stack.h"
#include "operations.h"
#include "operations.h"
#include "bench.h"
#include "algo_simple.h"
#include "algo_medium.h"
#include "algo_complex.h"
#include "algo_adaptive.h"

#endif
