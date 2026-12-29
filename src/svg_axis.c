/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   svg_axis.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 16:00:00 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/29 16:00:00 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "svg.h"
#include <math.h>
#include <string.h>

/* Smallest distance between two ticks, in font sizes. */
#define GAP 4.5

/* Rounds step up to 1, 2 or 5 times a power of 10. */
static double	tick_step(double step)
{
	double	power;

	power = pow(10, floor(log10(step)));
	if (step <= power)
		return (power);
	if (step <= 2 * power)
		return (2 * power);
	if (step <= 5 * power)
		return (5 * power);
	return (10 * power);
}

/* Puts the i-th tick in v. False when there are no more ticks. */
static bool	tick_get(t_range r, double step, size_t i, double *v)
{
	*v = (ceil(r.min / step) + i) * step + 0.0;
	return (i <= r.width / step + 1 && *v <= r.min + r.width);
}

/* Center of a label at x, moved if needed to stay between the box sides. */
static double	label_x(t_box b, double x, const char *label, double size)
{
	double	half;

	half = strlen(label) * size * 0.32;
	return (fmax(b.x + half, fmin(b.x + b.w - half, x)));
}

/* Ticks and values under the box b, whose width covers the range r. */
void	svg_ticks_x(FILE *f, t_range r, t_box b, double size)
{
	char	label[32];
	double	v;
	double	x;
	double	step;
	size_t	i;

	step = tick_step(r.width * GAP * size / b.w);
	i = 0;
	while (tick_get(r, step, i, &v))
	{
		x = b.x + (v - r.min) / r.width * b.w;
		snprintf(label, sizeof(label), "%g", v);
		fprintf(f, "<path stroke=\"#888888\" d=\"M%.1f %.1fv4\"/>\n",
			x, b.y + b.h);
		svg_text(f, (t_text){label_x(b, x, label, size),
			b.y + b.h + 4 + size, size, "middle"}, label);
		i++;
	}
}

/* Ticks and values left of the box b, whose height covers the range r. */
void	svg_ticks_y(FILE *f, t_range r, t_box b, double size)
{
	char	label[32];
	double	v;
	double	y;
	double	step;
	size_t	i;

	step = tick_step(r.width * GAP * size / b.h);
	i = 0;
	while (tick_get(r, step, i, &v))
	{
		y = b.y + b.h - (v - r.min) / r.width * b.h;
		snprintf(label, sizeof(label), "%g", v);
		fprintf(f, "<path stroke=\"#888888\" d=\"M%.1f %.1fh-4\"/>\n", b.x, y);
		svg_text(f, (t_text){b.x - 6, y + size * 0.35, size, "end"}, label);
		i++;
	}
}
