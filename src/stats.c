/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stats.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dslr.h"
#include <math.h>

double	stat_mean(const double *v, size_t n)
{
	double	sum;
	size_t	i;

	if (n == 0)
		return (NAN);
	sum = 0;
	i = 0;
	while (i < n)
		sum += v[i++];
	return (sum / n);
}

/* Sample standard deviation: divides by n - 1, as pandas does. */
double	stat_std(const double *v, size_t n)
{
	double	mean;
	double	sum;
	size_t	i;

	if (n < 2)
		return (NAN);
	mean = stat_mean(v, n);
	sum = 0;
	i = 0;
	while (i < n)
	{
		sum += (v[i] - mean) * (v[i] - mean);
		i++;
	}
	return (sqrt(sum / (n - 1)));
}

double	stat_min(const double *v, size_t n)
{
	double	min;
	size_t	i;

	if (n == 0)
		return (NAN);
	min = v[0];
	i = 1;
	while (i < n)
	{
		if (v[i] < min)
			min = v[i];
		i++;
	}
	return (min);
}

double	stat_max(const double *v, size_t n)
{
	double	max;
	size_t	i;

	if (n == 0)
		return (NAN);
	max = v[0];
	i = 1;
	while (i < n)
	{
		if (v[i] > max)
			max = v[i];
		i++;
	}
	return (max);
}

/* p in [0, 1]. Interpolates linearly between the two closest ranks. */
double	stat_percentile(const double *sorted, size_t n, double p)
{
	double	pos;
	size_t	low;

	if (n == 0)
		return (NAN);
	pos = p * (n - 1);
	low = (size_t)pos;
	if (low + 1 >= n)
		return (sorted[n - 1]);
	return (sorted[low] + (pos - low) * (sorted[low + 1] - sorted[low]));
}
