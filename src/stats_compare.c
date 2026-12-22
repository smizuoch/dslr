/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stats_compare.c                                    :+:      :+:    :+:   */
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

/* Copies columns a and b in x and y, only the rows where both exist. */
static size_t	get_pairs(const t_table *t, const size_t col[2],
	double *x, double *y)
{
	size_t	r;
	size_t	n;

	n = 0;
	r = 0;
	while (r < t->rows)
	{
		x[n] = table_num(t, r, col[0]);
		y[n] = table_num(t, r, col[1]);
		if (!isnan(x[n]) && !isnan(y[n]))
			n++;
		r++;
	}
	return (n);
}

/* sum((x - mean(x)) * (y - mean(y))) */
static double	codeviation(const double *x, const double *y, size_t n)
{
	double	mx;
	double	my;
	double	sum;
	size_t	i;

	mx = stat_mean(x, n);
	my = stat_mean(y, n);
	sum = 0;
	i = 0;
	while (i < n)
	{
		sum += (x[i] - mx) * (y[i] - my);
		i++;
	}
	return (sum);
}

/* Linear correlation, in [-1, 1]. */
double	stat_pearson(const t_table *t, size_t a, size_t b)
{
	double	*x;
	double	*y;
	size_t	n;
	double	scale;
	double	result;

	x = xcalloc(t->rows, sizeof(*x));
	y = xcalloc(t->rows, sizeof(*y));
	n = get_pairs(t, (size_t [2]){a, b}, x, y);
	scale = codeviation(x, x, n) * codeviation(y, y, n);
	result = 0;
	if (scale > 0)
		result = codeviation(x, y, n) / sqrt(scale);
	free(x);
	free(y);
	return (result);
}

/*
** Kolmogorov-Smirnov distance: the largest gap between the two cumulative
** distributions. 0 = same distribution, 1 = no overlap at all.
*/
double	stat_ks(const t_sample *a, const t_sample *b)
{
	size_t	i;
	size_t	j;
	double	v;
	double	worst;

	i = 0;
	j = 0;
	worst = 0;
	while (i < a->n && j < b->n)
	{
		v = fmin(a->v[i], b->v[j]);
		while (i < a->n && a->v[i] == v)
			i++;
		while (j < b->n && b->v[j] == v)
			j++;
		v = fabs((double)i / a->n - (double)j / b->n);
		if (v > worst)
			worst = v;
	}
	return (worst);
}
