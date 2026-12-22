/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sample.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dslr.h"
#include <math.h>
#include <stdlib.h>

static int	cmp_double(const void *a, const void *b)
{
	double	x;
	double	y;

	x = *(const double *)a;
	y = *(const double *)b;
	return ((x > y) - (x < y));
}

/* Values of one column, for one house or for every row with NO_HOUSE. */
t_sample	sample_get(const t_table *t, size_t col, size_t house)
{
	t_sample	s;
	size_t		r;
	double		v;

	s.v = xcalloc(t->rows, sizeof(*s.v));
	s.n = 0;
	r = 0;
	while (r < t->rows)
	{
		v = table_num(t, r, col);
		if (!isnan(v) && (house == NO_HOUSE || t->row_house[r] == house))
		{
			s.v[s.n] = v;
			s.n++;
		}
		r++;
	}
	qsort(s.v, s.n, sizeof(*s.v), cmp_double);
	return (s);
}

t_range	range_get(const t_table *t, size_t col)
{
	t_sample	s;
	t_range		range;

	s = sample_get(t, col, NO_HOUSE);
	range.min = stat_min(s.v, s.n);
	range.width = stat_max(s.v, s.n) - range.min;
	if (!(range.width > 0))
		range.width = 1;
	free(s.v);
	return (range);
}
