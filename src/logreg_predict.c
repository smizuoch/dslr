/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logreg_predict.c                                   :+:      :+:    :+:   */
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

/* The scores of one student, standardized as in training. x[0] = 1. */
static void	fill_student(const t_table *t, const t_table *w, size_t row,
	double *x)
{
	size_t	*col;
	size_t	j;
	double	v;

	col = weights_columns(w, t);
	x[0] = 1;
	j = 1;
	while (j < w->rows)
	{
		v = table_num(t, row, col[j]);
		x[j] = 0;
		if (!isnan(v))
			x[j] = (v - table_num(w, j, W_MEAN)) / table_num(w, j, W_STD);
		j++;
	}
	free(col);
}

/* theta . x, with the weights stored in column h of the weights file. */
static double	score(const t_table *w, size_t h, const double *x)
{
	double	z;
	size_t	j;

	z = 0;
	j = 0;
	while (j < w->rows)
	{
		z += table_num(w, j, h) * x[j];
		j++;
	}
	return (z);
}

/* The highest theta . x is also the highest probability g(theta . x). */
static const char	*predict(const t_table *w, const double *x)
{
	size_t	best;
	size_t	h;

	best = W_HOUSE;
	h = W_HOUSE + 1;
	while (h < w->cols)
	{
		if (score(w, h, x) > score(w, best, x))
			best = h;
		h++;
	}
	return (w->header[best]);
}

static void	write_houses(const t_table *t, const t_table *w, FILE *f)
{
	size_t	index;
	size_t	r;
	double	*x;

	index = table_find(t, INDEX_COLUMN);
	x = xcalloc(w->rows, sizeof(*x));
	fprintf(f, "%s,%s\n", INDEX_COLUMN, HOUSE_COLUMN);
	r = 0;
	while (r < t->rows)
	{
		fill_student(t, w, r, x);
		if (index < t->cols)
			csv_write_field(f, table_cell(t, r, index));
		else
			fprintf(f, "%zu", r);
		fputc(',', f);
		csv_write_field(f, predict(w, x));
		fputc('\n', f);
		r++;
	}
	free(x);
}

int	main(int ac, char **av)
{
	t_table	t;
	t_table	w;
	FILE	*f;

	if (ac != 3)
		die("usage", "logreg_predict dataset_test.csv weights.csv");
	t = table_load(av[1]);
	w = weights_load(av[2]);
	free(weights_columns(&w, &t));
	f = xopen(HOUSES_FILE, "w");
	write_houses(&t, &w, f);
	xclose(f, HOUSES_FILE);
	printf("%zu predictions written to %s\n", t.rows, HOUSES_FILE);
	table_free(&w);
	table_free(&t);
	return (0);
}
