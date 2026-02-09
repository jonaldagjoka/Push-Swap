/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgjoka <jgjoka@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 18:34:19 by jgjoka            #+#    #+#             */
/*   Updated: 2025/12/15 19:18:17 by jgjoka           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
int find_min_position(t_stack *stack)
{
    int i;
    int min_pos;
    int min_val;
     
    if(!stack || stack->size==0)
     return (0);
min_pos=0;
min_val=stack->array[0];
i=1;
while(i<stack->size)
{
    if(stack->array[i]<min_val)
    {
        min_val=stack->array[i];
        min_pos=i;
    }
    i++;
}
return (min_pos);

    
}

void move_min_to_top(t_stack *a,t_op_count *ops)
{
    int min_pos;
    int size;
    
   min_pos=find_min_position(a);
    size=a->size;
    if(min_pos <=size/2)
    {
        while(min_pos>0)
        {
            ra(a,ops);
            min_pos--;
            
        }
    }
    else{
        while(min_pos <size)
        {
            rra(a,ops);
            min_pos++;
        }
    }
}
void sort_simple(t_stack *a,t_stack *b,t_op_count *ops)
{
    int size;
    size=a->size;
    while(size>0)
    {
        move_min_to_top(a,ops);
        if(b->size==0 || a->array[0]>b->array[0])
            pb(a,b,ops);
        else
            pa(b,a,ops);
        size--;
    }
    while(b->size>0)
    {
        pa(b,a,ops);
    }
}