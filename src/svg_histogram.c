/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   svg_histogram.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "svg.h"
#include <stdlib.h>

/* Share of the house's students in each bin. */
static void	fill_bins(const t_table *t, size_t col, size_t house, double *share)
{
	t_range		range;
	t_sample	s;
	size_t		i;
	size_t		bin;

	range = range_get(t, col);
	s = sample_get(t, col, house);
	i = 0;
	while (i < s.n)
	{
		bin = (s.v[i] - range.min) / range.width * BINS;
		if (bin >= BINS)
			bin = BINS - 1;
		share[bin] += 1.0 / s.n;
		i++;
	}
	free(s.v);
}

/* The bars of one house. top is the share drawn at 95% of the height. */
static void	draw_bins(FILE *f, const double *share, double top, t_box b)
{
	size_t	i;
	double	height;

	i = 0;
	while (i < BINS)
	{
		height = share[i] / top * b.h * 0.95;
		if (height > 0)
			fprintf(f, "M%.1f %.1fv%.1fh%.1fv%.1fz", b.x + i * b.w / BINS,
				b.y + b.h, -height, b.w / BINS, height);
		i++;
	}
}

/* One translucent histogram per house. */
void	svg_histogram(FILE *f, const t_table *t, size_t col, t_box b)
{
	double	*share;
	double	top;
	size_t	h;

	share = xcalloc(t->n_houses * BINS, sizeof(*share));
	h = 0;
	while (h < t->n_houses)
	{
		fill_bins(t, col, h, share + h * BINS);
		h++;
	}
	top = stat_max(share, t->n_houses * BINS);
	h = 0;
	while (h < t->n_houses)
	{
		fprintf(f, "<path fill=\"%s\" fill-opacity=\"0.45\" d=\"",
			svg_color(h));
		draw_bins(f, share + h * BINS, top, b);
		fputs("\"/>\n", f);
		h++;
	}
	free(share);
}
