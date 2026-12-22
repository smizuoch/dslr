/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_houses.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dslr.h"
#include <stdlib.h>
#include <string.h>

static int	cmp_str(const void *a, const void *b)
{
	return (strcmp(*(char *const *)a, *(char *const *)b));
}

static size_t	find_house(const t_table *t, const char *name)
{
	size_t	h;

	h = 0;
	while (h < t->n_houses)
	{
		if (!strcmp(t->house[h], name))
			return (h);
		h++;
	}
	return (NO_HOUSE);
}

static void	collect_houses(t_table *t, size_t col)
{
	size_t	r;
	char	*name;

	r = 0;
	while (r < t->rows)
	{
		name = table_cell(t, r, col);
		if (*name && find_house(t, name) == NO_HOUSE)
		{
			t->house = xrealloc(t->house, t->n_houses + 1, sizeof(name));
			t->house[t->n_houses] = name;
			t->n_houses++;
		}
		r++;
	}
	if (t->n_houses)
		qsort(t->house, t->n_houses, sizeof(*t->house), cmp_str);
}

void	table_parse_houses(t_table *t)
{
	size_t	col;
	size_t	r;

	col = table_find(t, HOUSE_COLUMN);
	if (col < t->cols)
		collect_houses(t, col);
	t->row_house = xcalloc(t->rows, sizeof(*t->row_house));
	r = 0;
	while (r < t->rows)
	{
		t->row_house[r] = NO_HOUSE;
		if (col < t->cols)
			t->row_house[r] = find_house(t, table_cell(t, r, col));
		r++;
	}
}
