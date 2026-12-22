/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dslr.h"
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void	die(const char *subject, const char *msg)
{
	fprintf(stderr, "error: %s: %s\n", subject, msg);
	exit(EXIT_FAILURE);
}

void	*xcalloc(size_t n, size_t size)
{
	void	*p;

	if (n == 0)
		n = 1;
	p = calloc(n, size);
	if (!p)
		die("memory", strerror(ENOMEM));
	return (p);
}

void	*xrealloc(void *p, size_t n, size_t size)
{
	if (n > SIZE_MAX / size)
		die("memory", strerror(ENOMEM));
	p = realloc(p, n * size);
	if (!p)
		die("memory", strerror(ENOMEM));
	return (p);
}

FILE	*xopen(const char *path, const char *mode)
{
	FILE	*f;

	f = fopen(path, mode);
	if (!f)
		die(path, strerror(errno));
	return (f);
}

void	xclose(FILE *f, const char *path)
{
	bool	failed;

	failed = (ferror(f) != 0);
	if (fclose(f) != 0 || failed)
		die(path, "write failed");
}
