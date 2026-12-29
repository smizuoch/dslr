/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pair_plot.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "svg.h"
#include <stdlib.h>

#define OUT "pair_plot.svg"
#define CELL 150
#define LEFT 50
#define TOP 70
#define DOT 1.5

/* A histogram on the diagonal, a scatter plot everywhere else. */
static void	draw_cell(FILE *f, const t_table *t, const t_scatter *p)
{
	t_text	title;

	title = (t_text){p->box.x + p->box.w / 2, p->box.y + 12, 9, "middle"};
	if (p->cx == p->cy)
	{
		svg_histogram(f, t, p->cx, p->box);
		svg_text(f, title, t->header[p->cx]);
	}
	else
		svg_scatter(f, t, p);
	svg_frame(f, p->box, false);
	title.y = TOP - 8;
	if (p->box.y == TOP)
		svg_text(f, title, t->header[p->cx]);
}

static void	draw_grid(FILE *f, const t_table *t, const size_t *col, size_t n)
{
	t_scatter	p;
	size_t		x;
	size_t		y;

	p.dot = DOT;
	y = 0;
	while (y < n)
	{
		x = 0;
		while (x < n)
		{
			p.cx = col[x];
			p.cy = col[y];
			p.box = (t_box){LEFT + x * CELL, TOP + y * CELL,
				CELL - 6, CELL - 6};
			draw_cell(f, t, &p);
			x++;
		}
		y++;
	}
}

/* Scores under the last row and left of the first column. The first cell of
** that column is a histogram: its height is not a score. */
static void	draw_axes(FILE *f, const t_table *t, const size_t *col, size_t n)
{
	t_box	b;
	size_t	i;

	i = 0;
	while (i < n)
	{
		b = (t_box){LEFT + i * CELL + DOT, TOP + (n - 1) * CELL,
			CELL - 6 - 2 * DOT, CELL - 6};
		svg_ticks_x(f, range_get(t, col[i]), b, 8);
		b = (t_box){LEFT, TOP + i * CELL + DOT, CELL - 6, CELL - 6 - 2 * DOT};
		if (i > 0)
			svg_ticks_y(f, range_get(t, col[i]), b, 8);
		i++;
	}
}

int	main(int ac, char **av)
{
	t_table	t;
	size_t	*col;
	size_t	n;
	FILE	*f;

	if (ac != 2)
		die("usage", "pair_plot dataset_train.csv");
	t = table_load(av[1]);
	if (!t.n_houses)
		die(av[1], "no value in \"" HOUSE_COLUMN "\"");
	col = table_features(&t, &n);
	f = svg_open(OUT, LEFT * 2 + n * CELL, TOP + n * CELL + 20);
	svg_legend(f, &t, LEFT, 28);
	draw_grid(f, &t, col, n);
	draw_axes(f, &t, col, n);
	svg_close(f, OUT);
	svg_show(OUT);
	free(col);
	table_free(&t);
	return (0);
}
