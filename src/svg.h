/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   svg.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SVG_H
# define SVG_H

# include "dslr.h"

# define BINS 25

typedef struct s_box
{
	double	x;
	double	y;
	double	w;
	double	h;
}	t_box;

/* Where and how to write a text. anchor is "start", "middle" or "end". */
typedef struct s_text
{
	double	x;
	double	y;
	double	size;
	char	*anchor;
}	t_text;

/* Column cx against column cy, drawn in box with points of size dot. */
typedef struct s_scatter
{
	size_t	cx;
	size_t	cy;
	t_box	box;
	double	dot;
}	t_scatter;

/* svg.c */
FILE		*svg_open(const char *path, double w, double h);
void		svg_close(FILE *f, const char *path);
void		svg_text(FILE *f, t_text at, const char *text);
void		svg_frame(FILE *f, t_box b, bool highlight);
void		svg_legend(FILE *f, const t_table *t, double x, double y);

/* lang.c */
const char	*tr(const char *text);

/* svg_util.c */
const char	*svg_color(size_t house);
void		svg_show(const char *path);

/* svg_axis.c */
void		svg_ticks_x(FILE *f, t_range r, t_box b, double size);
void		svg_ticks_y(FILE *f, t_range r, t_box b, double size);

/* svg_histogram.c, svg_scatter.c */
void		svg_histogram(FILE *f, const t_table *t, size_t col, t_box b);
void		svg_scatter(FILE *f, const t_table *t, const t_scatter *p);

#endif
