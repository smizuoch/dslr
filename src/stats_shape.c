/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stats_shape.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 02:21:35 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 02:21:35 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dslr.h"
#include <math.h>

/* sum(((x - mean) / std)^power) */
static double	standardized_sum(const double *v, size_t n, int power)
{
	double	mean;
	double	std;
	double	sum;
	size_t	i;

	mean = stat_mean(v, n);
	std = stat_std(v, n);
	sum = 0;
	i = 0;
	while (i < n)
	{
		sum += pow((v[i] - mean) / std, power);
		i++;
	}
	return (sum);
}

/* Asymmetry: 0 = symmetric, > 0 = longer tail on the right. */
double	stat_skewness(const double *v, size_t n)
{
	double	m;

	if (n < 3 || !(stat_std(v, n) > 0))
		return (NAN);
	m = n;
	return (m / ((m - 1) * (m - 2)) * standardized_sum(v, n, 3));
}

/* Weight of the tails, compared with a normal distribution (0). */
double	stat_kurtosis(const double *v, size_t n)
{
	double	m;
	double	scale;

	if (n < 4 || !(stat_std(v, n) > 0))
		return (NAN);
	m = n;
	scale = m * (m + 1) / ((m - 1) * (m - 2) * (m - 3));
	return (scale * standardized_sum(v, n, 4)
		- 3 * (m - 1) * (m - 1) / ((m - 2) * (m - 3)));
}
