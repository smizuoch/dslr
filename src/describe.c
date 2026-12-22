/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   describe.c                                         :+:      :+:    :+:   */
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

#define N_STATS 14

/* Fills the N_STATS values of one column, in the order of the printed rows. */
static void	compute(const t_table *t, size_t col, double *stat)
{
	t_sample	s;

	s = sample_get(t, col, NO_HOUSE);
	stat[0] = s.n;
	stat[1] = stat_mean(s.v, s.n);
	stat[2] = stat_std(s.v, s.n);
	stat[3] = stat_min(s.v, s.n);
	stat[4] = stat_percentile(s.v, s.n, 0.25);
	stat[5] = stat_percentile(s.v, s.n, 0.50);
	stat[6] = stat_percentile(s.v, s.n, 0.75);
	stat[7] = stat_max(s.v, s.n);
	stat[8] = t->rows - s.n;
	stat[9] = stat[2] * stat[2];
	stat[10] = stat[7] - stat[3];
	stat[11] = stat[6] - stat[4];
	stat[12] = stat_skewness(s.v, s.n);
	stat[13] = stat_kurtosis(s.v, s.n);
	free(s.v);
}

static int	width(const char *name)
{
	size_t	len;

	len = strlen(name);
	if (len < 14)
		len = 14;
	return (len + 2);
}

static void	print_header(const t_table *t, const size_t *col, size_t n)
{
	size_t	i;

	printf("%-9s", "");
	i = 0;
	while (i < n)
	{
		printf("%*s", width(t->header[col[i]]), t->header[col[i]]);
		i++;
	}
	printf("\n");
}

static void	print_stats(const t_table *t, const size_t *col, size_t n,
	const double *stat)
{
	static const char	*name[N_STATS] = {
		"Count", "Mean", "Std", "Min", "25%", "50%", "75%", "Max",
		"Missing", "Variance", "Range", "IQR", "Skewness", "Kurtosis"};
	size_t				k;
	size_t				i;

	k = 0;
	while (k < N_STATS)
	{
		printf("%-9s", name[k]);
		i = 0;
		while (i < n)
		{
			printf("%*.6f", width(t->header[col[i]]), stat[i * N_STATS + k]);
			i++;
		}
		printf("\n");
		k++;
	}
}

int	main(int ac, char **av)
{
	t_table	t;
	size_t	*col;
	size_t	n;
	size_t	i;
	double	*stat;

	if (ac != 2)
		die("usage", "describe dataset.csv");
	t = table_load(av[1]);
	col = table_features(&t, &n);
	stat = xcalloc(n * N_STATS, sizeof(*stat));
	i = 0;
	while (i < n)
	{
		compute(&t, col[i], stat + i * N_STATS);
		i++;
	}
	print_header(&t, col, n);
	print_stats(&t, col, n, stat);
	free(stat);
	free(col);
	table_free(&t);
	return (0);
}
