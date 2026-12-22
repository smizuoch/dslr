/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   weights.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logreg.h"
#include <math.h>
#include <string.h>

static void	save_row(FILE *f, const t_table *t, const t_model *m, size_t j)
{
	size_t	h;

	if (j == 0)
		fputs("Bias", f);
	else
		csv_write_field(f, t->header[m->col[j]]);
	fprintf(f, ",%.17g,%.17g", m->mean[j], m->std[j]);
	h = 0;
	while (h < t->n_houses)
	{
		fprintf(f, ",%.17g", m->theta[h * m->n + j]);
		h++;
	}
	fputc('\n', f);
}

void	weights_save(const t_table *t, const t_model *m)
{
	FILE	*f;
	size_t	i;

	f = xopen(WEIGHTS_FILE, "w");
	fputs("Feature,Mean,Std", f);
	i = 0;
	while (i < t->n_houses)
	{
		fputc(',', f);
		csv_write_field(f, t->house[i]);
		i++;
	}
	fputc('\n', f);
	i = 0;
	while (i < m->n)
	{
		save_row(f, t, m, i);
		i++;
	}
	xclose(f, WEIGHTS_FILE);
	printf("Weights written to %s\n", WEIGHTS_FILE);
}

static void	check_row(const t_table *w, size_t row, const char *path)
{
	size_t	c;

	c = W_MEAN;
	while (c < w->cols)
	{
		if (isnan(table_num(w, row, c)))
			die(path, "missing or bad number");
		c++;
	}
	if (!(table_num(w, row, W_STD) > 0))
		die(path, "Std must be positive");
}

t_table	weights_load(const char *path)
{
	t_table	w;
	size_t	r;

	w = table_load(path);
	if (w.cols <= W_HOUSE || strcmp(w.header[W_NAME], "Feature")
		|| strcmp(table_cell(&w, 0, W_NAME), "Bias"))
		die(path, "not a weights file made by logreg_train");
	r = 0;
	while (r < w.rows)
	{
		check_row(&w, r, path);
		r++;
	}
	return (w);
}

/* For each row of the weights file, the column of that feature in t. */
size_t	*weights_columns(const t_table *w, const t_table *t)
{
	size_t	*col;
	size_t	j;

	col = xcalloc(w->rows, sizeof(*col));
	j = 1;
	while (j < w->rows)
	{
		col[j] = table_find(t, table_cell(w, j, W_NAME));
		if (col[j] == t->cols)
			die(table_cell(w, j, W_NAME), "no such column in the dataset");
		j++;
	}
	return (col);
}
