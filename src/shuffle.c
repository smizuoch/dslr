/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shuffle.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 02:21:35 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 02:21:35 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logreg.h"
#include <stdint.h>

/* Xorshift generator. The seed is fixed, so a training can be reproduced. */
static uint64_t	random_next(void)
{
	static uint64_t	state = 42;

	state ^= state << 13;
	state ^= state >> 7;
	state ^= state << 17;
	return (state);
}

static void	swap_students(t_set *s, size_t a, size_t b)
{
	size_t	j;
	size_t	house;
	double	x;

	house = s->house[a];
	s->house[a] = s->house[b];
	s->house[b] = house;
	j = 0;
	while (j < s->n)
	{
		x = s->x[a * s->n + j];
		s->x[a * s->n + j] = s->x[b * s->n + j];
		s->x[b * s->n + j] = x;
		j++;
	}
}

/* Fisher-Yates shuffle: every order is equally likely. */
void	set_shuffle(t_set *s)
{
	size_t	i;

	i = s->m;
	while (i > 1)
	{
		swap_students(s, i - 1, random_next() % i);
		i--;
	}
}
