/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dslr.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DSLR_H
# define DSLR_H

# include <stdbool.h>
# include <stddef.h>
# include <stdio.h>

# define HOUSE_COLUMN "Hogwarts House"
# define INDEX_COLUMN "Index"

/* House of a student whose house is unknown. SIZE_MAX, never a real index. */
# define NO_HOUSE 18446744073709551615UL

/*
** A CSV file in memory.
** cell      : cell[row * cols + col], "" when missing
** num       : same layout, NAN when missing or not a number
** numeric   : per column, true when every non-empty cell is a number
** house     : distinct house names, sorted
** row_house : per row, index in house[], or NO_HOUSE
*/
typedef struct s_table
{
	size_t	rows;
	size_t	row_cap;
	size_t	cols;
	char	**header;
	char	**cell;
	double	*num;
	bool	*numeric;
	size_t	n_houses;
	char	**house;
	size_t	*row_house;
}	t_table;

/* The values of one column, sorted, without the missing ones. */
typedef struct s_sample
{
	double	*v;
	size_t	n;
}	t_sample;

/* Smallest value and width of a column. The width is never 0. */
typedef struct s_range
{
	double	min;
	double	width;
}	t_range;

/* util.c */
void		die(const char *subject, const char *msg);
void		*xcalloc(size_t n, size_t size);
void		*xrealloc(void *p, size_t n, size_t size);
FILE		*xopen(const char *path, const char *mode);
void		xclose(FILE *f, const char *path);

/* csv_split.c */
void		die_line(const char *path, size_t line, const char *msg);
char		**csv_split(char *line, size_t *n, const char *path, size_t no);

/* csv_load.c */
t_table		table_load(const char *path);
void		table_free(t_table *t);

/* parse_numbers.c, parse_houses.c */
void		table_parse_numbers(t_table *t);
void		table_parse_houses(t_table *t);

/* table.c */
size_t		table_find(const t_table *t, const char *name);
size_t		*table_features(const t_table *t, size_t *n);
double		table_num(const t_table *t, size_t row, size_t col);
char		*table_cell(const t_table *t, size_t row, size_t col);
void		csv_write_field(FILE *f, const char *s);

/* sample.c */
t_sample	sample_get(const t_table *t, size_t col, size_t house);
t_range		range_get(const t_table *t, size_t col);

/* stats.c */
double		stat_mean(const double *v, size_t n);
double		stat_std(const double *v, size_t n);
double		stat_min(const double *v, size_t n);
double		stat_max(const double *v, size_t n);
double		stat_percentile(const double *sorted, size_t n, double p);

/* stats_shape.c */
double		stat_skewness(const double *v, size_t n);
double		stat_kurtosis(const double *v, size_t n);

/* stats_compare.c */
double		stat_pearson(const t_table *t, size_t a, size_t b);
double		stat_ks(const t_sample *a, const t_sample *b);

#endif
