/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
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

/* The number written in s, or NAN when s is empty or is not a number. */
static double	parse_cell(const char *s)
{
	char	*end;
	double	v;

	v = strtod(s, &end);
	if (!*s || *end || !isfinite(v))
		return (NAN);
	return (v);
}

/* A column is numeric when it has numbers and nothing else. */
static bool	parse_column(t_table *t, size_t col)
{
	size_t	r;
	double	v;
	bool	number;
	bool	other;

	number = false;
	other = false;
	r = 0;
	while (r < t->rows)
	{
		v = parse_cell(table_cell(t, r, col));
		t->num[r * t->cols + col] = v;
		if (!isnan(v))
			number = true;
		else if (*table_cell(t, r, col))
			other = true;
		r++;
	}
	return (number && !other);
}

void	table_parse_numbers(t_table *t)
{
	size_t	c;

	t->num = xcalloc(t->rows * t->cols, sizeof(*t->num));
	t->numeric = xcalloc(t->cols, sizeof(*t->numeric));
	c = 0;
	while (c < t->cols)
	{
		t->numeric[c] = parse_column(t, c);
		c++;
	}
}
