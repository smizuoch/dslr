/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scatter_plot.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "svg.h"
#include <math.h>
#include <stdlib.h>

#define OUT "scatter_plot.svg"

/* Puts in p the two features with the strongest correlation, returns it. */
static double	most_similar(const t_table *t, const size_t *col, size_t n,
	t_scatter *p)
{
	size_t	i;
	size_t	j;
	double	r;
	double	best;

	best = 0;
	i = 0;
	while (i < n)
	{
		j = i + 1;
		while (j < n)
		{
			r = stat_pearson(t, col[i], col[j]);
			if (fabs(r) > fabs(best))
			{
				best = r;
				p->cx = col[i];
				p->cy = col[j];
			}
			j++;
		}
		i++;
	}
	return (best);
}

static void	draw(const t_table *t, const t_scatter *p)
{
	FILE		*f;
	const t_box	b = p->box;

	f = svg_open(OUT, 820, 640);
	svg_legend(f, t, 60, 28);
	svg_scatter(f, t, p);
	svg_frame(f, b, false);
	svg_ticks_x(f, range_get(t, p->cx),
		(t_box){b.x + p->dot, b.y, b.w - 2 * p->dot, b.h}, 11);
	svg_ticks_y(f, range_get(t, p->cy),
		(t_box){b.x, b.y + p->dot, b.w, b.h - 2 * p->dot}, 11);
	svg_text(f, (t_text){420, 622, 15, "middle"}, t->header[p->cx]);
	fputs("<g transform=\"rotate(-90 22 320)\">", f);
	svg_text(f, (t_text){22, 320, 15, "middle"}, t->header[p->cy]);
	fputs("</g>\n", f);
	svg_close(f, OUT);
	svg_show(OUT);
}

int	main(int ac, char **av)
{
	t_table		t;
	size_t		*col;
	size_t		n;
	t_scatter	p;
	double		r;

	if (ac != 2)
		die("usage", "scatter_plot dataset_train.csv");
	t = table_load(av[1]);
	if (!t.n_houses)
		die(av[1], "no value in \"" HOUSE_COLUMN "\"");
	col = table_features(&t, &n);
	if (n < 2)
		die(av[1], "needs at least two features");
	p = (t_scatter){col[0], col[1], {60, 60, 720, 520}, 5};
	r = most_similar(&t, col, n, &p);
	printf("%s: %s / %s (%s %.4f)\n", tr("Most similar features"),
		tr(t.header[p.cx]), tr(t.header[p.cy]), tr("correlation"), r);
	draw(&t, &p);
	free(col);
	table_free(&t);
	return (0);
}
