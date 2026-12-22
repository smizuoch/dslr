/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   csv_load.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dslr.h"
#include <errno.h>
#include <stdlib.h>
#include <string.h>

static void	add_row(t_table *t, char **field)
{
	if (t->rows == t->row_cap)
	{
		t->row_cap = t->row_cap * 2 + 256;
		t->cell = xrealloc(t->cell, t->row_cap * t->cols, sizeof(*t->cell));
	}
	memcpy(t->cell + t->rows * t->cols, field, t->cols * sizeof(*field));
	t->rows++;
	free(field);
}

/* The first line is the header, the others must have as many fields. */
static void	parse_line(t_table *t, char *line, const char *path, size_t no)
{
	char	**field;
	size_t	n;

	line[strcspn(line, "\r\n")] = '\0';
	if (!*line)
		return ;
	field = csv_split(line, &n, path, no);
	if (!t->header)
	{
		t->header = field;
		t->cols = n;
		return ;
	}
	if (n != t->cols)
		die_line(path, no, "not the same number of fields as the header");
	add_row(t, field);
}

static void	read_file(t_table *t, const char *path)
{
	FILE	*f;
	char	*line;
	size_t	cap;
	size_t	no;

	f = xopen(path, "r");
	line = NULL;
	cap = 0;
	no = 1;
	errno = 0;
	while (getline(&line, &cap, f) != -1)
	{
		parse_line(t, line, path, no);
		no++;
	}
	if (ferror(f))
		die(path, strerror(errno));
	free(line);
	fclose(f);
}

t_table	table_load(const char *path)
{
	t_table	t;

	memset(&t, 0, sizeof(t));
	read_file(&t, path);
	if (!t.rows)
		die(path, "no data");
	table_parse_numbers(&t);
	table_parse_houses(&t);
	return (t);
}

void	table_free(t_table *t)
{
	size_t	i;

	i = 0;
	while (i < t->rows * t->cols)
		free(t->cell[i++]);
	i = 0;
	while (i < t->cols)
		free(t->header[i++]);
	free(t->cell);
	free(t->header);
	free(t->num);
	free(t->numeric);
	free(t->house);
	free(t->row_house);
	memset(t, 0, sizeof(*t));
}
