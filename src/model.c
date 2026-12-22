/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   model.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logreg.h"
#include <stdlib.h>
#include <string.h>

/*
** Features left out of the model:
** - Arithmancy and Care of Magical Creatures: the scores are spread the same
**   way in every house, so they say nothing (see histogram);
** - Defense Against the Dark Arts: duplicates Astronomy (see scatter_plot).
*/
static bool	is_excluded(const char *name)
{
	return (!strcmp(name, "Arithmancy")
		|| !strcmp(name, "Care of Magical Creatures")
		|| !strcmp(name, "Defense Against the Dark Arts"));
}

/* Keeps the chosen features in col[1], col[2]... col[0] is for the bias. */
static void	select_features(t_model *m, const t_table *t)
{
	size_t	*all;
	size_t	n;
	size_t	i;

	all = table_features(t, &n);
	m->col = xcalloc(n + 1, sizeof(*m->col));
	m->n = 1;
	i = 0;
	while (i < n)
	{
		if (!is_excluded(t->header[all[i]]))
		{
			m->col[m->n] = all[i];
			m->n++;
		}
		i++;
	}
	free(all);
	if (m->n == 1)
		die("dataset", "no feature left to train on");
}

void	model_init(t_model *m, const t_table *t)
{
	t_sample	s;
	size_t		j;

	select_features(m, t);
	m->mean = xcalloc(m->n, sizeof(*m->mean));
	m->std = xcalloc(m->n, sizeof(*m->std));
	m->theta = xcalloc(m->n * t->n_houses, sizeof(*m->theta));
	m->std[0] = 1;
	j = 1;
	while (j < m->n)
	{
		s = sample_get(t, m->col[j], NO_HOUSE);
		m->mean[j] = stat_mean(s.v, s.n);
		m->std[j] = stat_std(s.v, s.n);
		if (!(m->std[j] > 0))
			m->std[j] = 1;
		free(s.v);
		j++;
	}
}

void	model_free(t_model *m)
{
	free(m->col);
	free(m->mean);
	free(m->std);
	free(m->theta);
}
