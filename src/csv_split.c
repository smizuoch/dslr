/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   csv_split.c                                        :+:      :+:    :+:   */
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

void	die_line(const char *path, size_t line, const char *msg)
{
	fprintf(stderr, "error: %s:%zu: %s\n", path, line, msg);
	exit(EXIT_FAILURE);
}

static char	*xstrdup(const char *s)
{
	size_t	size;

	size = strlen(s) + 1;
	return (memcpy(xcalloc(size, 1), s, size));
}

/* Removes the quotes in place. *end is what follows, NULL if never closed. */
static void	unquote(char *s, char **end)
{
	char	*in;
	char	*out;

	in = s + 1;
	out = s;
	while (*in && (in[0] != '"' || in[1] == '"'))
	{
		if (*in == '"')
			in++;
		*out = *in;
		out++;
		in++;
	}
	*end = NULL;
	if (*in)
		*end = in + 1;
	*out = '\0';
}

/* Cuts one field out of *cursor, which becomes NULL after the last one. */
static char	*next_field(char **cursor, const char *path, size_t no)
{
	char	*start;
	char	*end;

	start = *cursor;
	end = start + strcspn(start, ",");
	if (*start == '"')
	{
		unquote(start, &end);
		if (!end || (*end && *end != ','))
			die_line(path, no, "badly quoted field");
	}
	*cursor = NULL;
	if (*end)
		*cursor = end + 1;
	*end = '\0';
	return (start);
}

char	**csv_split(char *line, size_t *n, const char *path, size_t no)
{
	char	**field;
	size_t	cap;

	field = NULL;
	cap = 0;
	*n = 0;
	while (line)
	{
		if (*n == cap)
		{
			cap = cap * 2 + 32;
			field = xrealloc(field, cap, sizeof(*field));
		}
		field[*n] = xstrdup(next_field(&line, path, no));
		*n += 1;
	}
	return (field);
}
