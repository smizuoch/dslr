/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   train.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 02:21:35 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 02:21:35 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logreg.h"
#include <math.h>
#include <stdlib.h>

#define BETA1 0.9
#define BETA2 0.999
#define EPSILON 0.00000001

static void	step_plain(t_state *st, const t_set *batch, double *theta)
{
	size_t	j;

	j = 0;
	while (j < batch->n)
	{
		theta[j] -= st->rate * st->grad[j] / batch->m;
		j++;
	}
}

/* The averages start at 0: dividing by 1 - beta^steps corrects that bias. */
static void	step_adam(t_state *st, const t_set *batch, double *theta)
{
	size_t	j;
	double	g;
	double	mean;
	double	var;

	j = 0;
	while (j < batch->n)
	{
		g = st->grad[j] / batch->m;
		st->mean[j] = BETA1 * st->mean[j] + (1 - BETA1) * g;
		st->var[j] = BETA2 * st->var[j] + (1 - BETA2) * g * g;
		mean = st->mean[j] / (1 - pow(BETA1, st->steps));
		var = st->var[j] / (1 - pow(BETA2, st->steps));
		theta[j] -= st->rate * mean / (sqrt(var) + EPSILON);
		j++;
	}
}

/* One pass over the students, one step per batch. The last may be smaller. */
static void	run_epoch(const t_set *s, size_t house, double *theta,
	t_state *st)
{
	t_set	batch;
	size_t	start;

	start = 0;
	while (start < s->m)
	{
		batch = *s;
		batch.x += start * s->n;
		batch.house += start;
		batch.m = s->m - start;
		if (batch.m > st->o->batch)
			batch.m = st->o->batch;
		gradient(&batch, house, theta, st->grad);
		st->steps++;
		if (st->o->adam)
			step_adam(st, &batch, theta);
		else
			step_plain(st, &batch, theta);
		start += batch.m;
	}
}

/*
** Gradient descent for "is this student in this house or not".
** The students are shuffled before each epoch, unless one batch has them all.
*/
void	train(t_set *s, size_t house, double *theta, const t_optim *o)
{
	t_state	st;
	size_t	epoch;

	st.o = o;
	st.grad = xcalloc(s->n, sizeof(*st.grad));
	st.mean = xcalloc(s->n, sizeof(*st.mean));
	st.var = xcalloc(s->n, sizeof(*st.var));
	st.steps = 0;
	epoch = 0;
	while (epoch < o->epochs)
	{
		st.rate = o->rate / (1 + o->decay * epoch);
		if (o->batch < s->m)
			set_shuffle(s);
		run_epoch(s, house, theta, &st);
		epoch++;
	}
	free(st.grad);
	free(st.mean);
	free(st.var);
}
