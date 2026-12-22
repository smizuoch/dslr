/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   table.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dslr.h"
#include <string.h>

/* Returns t->cols when there is no such column. */
size_t	table_find(const t_table *t, const char *name)
{
	size_t	c;

	c = 0;
	while (c < t->cols && strcmp(t->header[c], name))
		c++;
	return (c);
}

/* Numeric columns, except Index, which is a row number and not a feature. */
size_t	*table_features(const t_table *t, size_t *n)
{
	size_t	*col;
	size_t	c;

	col = xcalloc(t->cols, sizeof(*col));
	*n = 0;
	c = 0;
	while (c < t->cols)
	{
		if (t->numeric[c] && strcmp(t->header[c], INDEX_COLUMN))
		{
			col[*n] = c;
			*n += 1;
		}
		c++;
	}
	if (!*n)
		die("dataset", "no numerical feature");
	return (col);
}

double	table_num(const t_table *t, size_t row, size_t col)
{
	return (t->num[row * t->cols + col]);
}

char	*table_cell(const t_table *t, size_t row, size_t col)
{
	return (t->cell[row * t->cols + col]);
}

void	csv_write_field(FILE *f, const char *s)
{
	if (!strpbrk(s, ",\""))
	{
		fputs(s, f);
		return ;
	}
	fputc('"', f);
	while (*s)
	{
		if (*s == '"')
			fputc('"', f);
		fputc(*s, f);
		s++;
	}
	fputc('"', f);
}
