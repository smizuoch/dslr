/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   svg.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "svg.h"

FILE	*svg_open(const char *path, double w, double h)
{
	FILE	*f;

	f = xopen(path, "w");
	fprintf(f, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%g\" "
		"height=\"%g\" font-family=\"sans-serif\">\n"
		"<rect width=\"100%%\" height=\"100%%\" fill=\"white\"/>\n", w, h);
	return (f);
}

void	svg_close(FILE *f, const char *path)
{
	fputs("</svg>\n", f);
	xclose(f, path);
}

void	svg_text(FILE *f, t_text at, const char *text)
{
	fprintf(f, "<text x=\"%.1f\" y=\"%.1f\" font-size=\"%g\" "
		"text-anchor=\"%s\">", at.x, at.y, at.size, at.anchor);
	text = tr(text);
	while (*text)
	{
		if (*text == '&')
			fputs("&amp;", f);
		else if (*text == '<')
			fputs("&lt;", f);
		else
			fputc(*text, f);
		text++;
	}
	fputs("</text>\n", f);
}

void	svg_frame(FILE *f, t_box b, bool highlight)
{
	const char	*stroke;

	stroke = "stroke=\"#bbbbbb\" stroke-width=\"1\"";
	if (highlight)
		stroke = "stroke=\"black\" stroke-width=\"3\"";
	fprintf(f, "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" "
		"fill=\"none\" %s/>\n", b.x, b.y, b.w, b.h, stroke);
}

void	svg_legend(FILE *f, const t_table *t, double x, double y)
{
	size_t	h;

	h = 0;
	while (h < t->n_houses)
	{
		fprintf(f, "<rect x=\"%.1f\" y=\"%.1f\" width=\"12\" height=\"12\" "
			"fill=\"%s\"/>\n", x, y - 11, svg_color(h));
		svg_text(f, (t_text){x + 17, y, 13, "start"}, t->house[h]);
		x += 140;
		h++;
	}
}
