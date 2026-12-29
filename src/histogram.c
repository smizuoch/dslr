/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   histogram.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "svg.h"
#include <stdlib.h>

#define OUT "histogram.svg"
#define PER_ROW 4
#define W 300
#define H 200

/* Largest KS distance between two houses: small = all houses look alike. */
static double	heterogeneity(const t_table *t, size_t col)
{
	t_sample	*s;
	size_t		h;
	size_t		g;
	double		worst;

	s = xcalloc(t->n_houses, sizeof(*s));
	worst = 0;
	h = 0;
	while (h < t->n_houses)
	{
		s[h] = sample_get(t, col, h);
		g = 0;
		while (g < h)
		{
			if (stat_ks(&s[g], &s[h]) > worst)
				worst = stat_ks(&s[g], &s[h]);
			g++;
		}
		h++;
	}
	while (h > 0)
		free(s[--h].v);
	free(s);
	return (worst);
}

static size_t	most_homogeneous(const t_table *t, const size_t *col, size_t n)
{
	size_t	best;
	double	best_score;
	double	score;
	size_t	i;

	printf("%s:\n",
		tr("Largest gap between two houses (KS distance, 0 = identical)"));
	best = 0;
	best_score = 2;
	i = 0;
	while (i < n)
	{
		score = heterogeneity(t, col[i]);
		printf("  %.3f  %s\n", score, tr(t->header[col[i]]));
		if (score < best_score)
		{
			best_score = score;
			best = i;
		}
		i++;
	}
	printf("%s: %s\n", tr("Most homogeneous course"), tr(t->header[col[best]]));
	return (best);
}

static void	draw(FILE *f, const t_table *t, size_t i, bool highlight)
{
	t_box	b;
	size_t	*col;
	size_t	n;

	col = table_features(t, &n);
	b.x = 20 + i % PER_ROW * W;
	b.y = 70 + i / PER_ROW * H;
	b.w = W - 20;
	b.h = H - 40;
	svg_text(f, (t_text){b.x + b.w / 2, b.y - 8, 13, "middle"},
		t->header[col[i]]);
	svg_histogram(f, t, col[i], b);
	svg_frame(f, b, highlight);
	svg_ticks_x(f, range_get(t, col[i]), b, 10);
	free(col);
}

int	main(int ac, char **av)
{
	t_table	t;
	size_t	*col;
	size_t	n;
	size_t	best;
	FILE	*f;

	if (ac != 2)
		die("usage", "histogram dataset_train.csv");
	t = table_load(av[1]);
	if (t.n_houses < 2)
		die(av[1], "needs at least two houses in \"" HOUSE_COLUMN "\"");
	col = table_features(&t, &n);
	best = most_homogeneous(&t, col, n);
	free(col);
	f = svg_open(OUT, PER_ROW * W + 20, (n + PER_ROW - 1) / PER_ROW * H + 60);
	svg_legend(f, &t, 20, 28);
	while (n > 0)
	{
		n--;
		draw(f, &t, n, n == best);
	}
	svg_close(f, OUT);
	svg_show(OUT);
	table_free(&t);
	return (0);
}
