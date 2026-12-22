/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   descent.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logreg.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

double	dot(const double *a, const double *b, size_t n)
{
	double	sum;
	size_t	i;

	sum = 0;
	i = 0;
	while (i < n)
	{
		sum += a[i] * b[i];
		i++;
	}
	return (sum);
}

/* log(1 + e^z) without overflow. */
static double	softplus(double z)
{
	if (z > 0)
		return (z + log1p(exp(-z)));
	return (log1p(exp(z)));
}

/*
** J = -1/m * sum(y * log(h) + (1 - y) * log(1 - h)), with h = g(theta . x)
** -log(h) is softplus(-z) and -log(1 - h) is softplus(z).
*/
double	cost(const t_set *s, size_t house, const double *theta)
{
	double	sum;
	double	z;
	size_t	i;

	sum = 0;
	i = 0;
	while (i < s->m)
	{
		z = dot(theta, s->x + i * s->n, s->n);
		if (s->house[i] == house)
			sum += softplus(-z);
		else
			sum += softplus(z);
		i++;
	}
	return (sum / s->m);
}

/* grad[j] = sum((h - y) * x[j]), with h = 1 / (1 + e^(-theta . x)) */
static void	gradient(const t_set *s, size_t house, const double *theta,
	double *grad)
{
	const double	*x;
	double			error;
	size_t			i;
	size_t			j;

	memset(grad, 0, s->n * sizeof(*grad));
	i = 0;
	while (i < s->m)
	{
		x = s->x + i * s->n;
		error = 1 / (1 + exp(-dot(theta, x, s->n))) - (s->house[i] == house);
		j = 0;
		while (j < s->n)
		{
			grad[j] += error * x[j];
			j++;
		}
		i++;
	}
}

/* Batch gradient descent for "is this student in this house or not". */
void	train(const t_set *s, size_t house, double *theta)
{
	double	*grad;
	size_t	it;
	size_t	j;

	grad = xcalloc(s->n, sizeof(*grad));
	it = 0;
	while (it < ITERATIONS)
	{
		gradient(s, house, theta, grad);
		j = 0;
		while (j < s->n)
		{
			theta[j] -= LEARNING_RATE * grad[j] / s->m;
			j++;
		}
		it++;
	}
	free(grad);
}
