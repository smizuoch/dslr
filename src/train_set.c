/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   train_set.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logreg.h"
#include <math.h>
#include <stdlib.h>

/* Standardizes the scores. A missing one becomes the mean, that is 0. */
static void	fill_student(const t_table *t, const t_model *m, size_t row,
	double *x)
{
	size_t	j;
	double	v;

	x[0] = 1;
	j = 1;
	while (j < m->n)
	{
		v = table_num(t, row, m->col[j]);
		x[j] = 0;
		if (!isnan(v))
			x[j] = (v - m->mean[j]) / m->std[j];
		j++;
	}
}

/* Students whose house is unknown are skipped. */
t_set	set_build(const t_table *t, const t_model *m)
{
	t_set	s;
	size_t	r;

	s.m = 0;
	s.n = m->n;
	s.x = xcalloc(t->rows * s.n, sizeof(*s.x));
	s.house = xcalloc(t->rows, sizeof(*s.house));
	r = 0;
	while (r < t->rows)
	{
		if (t->row_house[r] != NO_HOUSE)
		{
			fill_student(t, m, r, s.x + s.m * s.n);
			s.house[s.m] = t->row_house[r];
			s.m++;
		}
		r++;
	}
	return (s);
}

void	set_free(t_set *s)
{
	free(s->x);
	free(s->house);
}

/* One-vs-all: the answer is the house with the highest score. */
static size_t	best_house(const double *x, const double *theta, size_t n,
	size_t n_houses)
{
	size_t	best;
	size_t	h;

	best = 0;
	h = 1;
	while (h < n_houses)
	{
		if (dot(theta + h * n, x, n) > dot(theta + best * n, x, n))
			best = h;
		h++;
	}
	return (best);
}

double	set_accuracy(const t_set *s, const double *theta, size_t n_houses)
{
	size_t	good;
	size_t	i;

	good = 0;
	i = 0;
	while (i < s->m)
	{
		if (best_house(s->x + i * s->n, theta, s->n, n_houses) == s->house[i])
			good++;
		i++;
	}
	return ((double)good / s->m);
}
