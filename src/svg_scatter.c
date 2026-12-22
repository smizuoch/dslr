/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   svg_scatter.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "svg.h"
#include <math.h>

/* Each point is a zero-length line with round ends: smaller than <circle>. */
static void	draw_points(FILE *f, const t_table *t, const t_scatter *p,
	size_t house)
{
	t_range	x;
	t_range	y;
	size_t	r;
	double	vx;
	double	vy;

	x = range_get(t, p->cx);
	y = range_get(t, p->cy);
	r = 0;
	while (r < t->rows)
	{
		vx = (table_num(t, r, p->cx) - x.min) / x.width;
		vy = (table_num(t, r, p->cy) - y.min) / y.width;
		if (t->row_house[r] == house && !isnan(vx) && !isnan(vy))
			fprintf(f, "M%.1f %.1fh0",
				p->box.x + p->dot + vx * (p->box.w - 2 * p->dot),
				p->box.y + p->box.h - p->dot
				- vy * (p->box.h - 2 * p->dot));
		r++;
	}
}

void	svg_scatter(FILE *f, const t_table *t, const t_scatter *p)
{
	size_t	h;

	h = 0;
	while (h < t->n_houses)
	{
		fprintf(f, "<path stroke=\"%s\" stroke-width=\"%g\" "
			"stroke-linecap=\"round\" stroke-opacity=\"0.6\" d=\"",
			svg_color(h), p->dot);
		draw_points(f, t, p, h);
		fputs("\"/>\n", f);
		h++;
	}
}
