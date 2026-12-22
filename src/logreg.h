/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logreg.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LOGREG_H
# define LOGREG_H

# include "dslr.h"

# define WEIGHTS_FILE "weights.csv"
# define HOUSES_FILE "houses.csv"
# define LEARNING_RATE 0.5
# define ITERATIONS 3000

/* Columns of the weights file: Feature, Mean, Std, then one per house. */
# define W_NAME 0
# define W_MEAN 1
# define W_STD 2
# define W_HOUSE 3

/*
** n     : number of weights per house, the bias (index 0) + the features
** col   : column of each feature in the table (col[0] is not used)
** mean  : used to standardize each feature (0 for the bias)
** std   : same (1 for the bias)
** theta : the weights, theta[house * n + j]
*/
typedef struct s_model
{
	size_t	n;
	size_t	*col;
	double	*mean;
	double	*std;
	double	*theta;
}	t_model;

/*
** The students, ready for training.
** m     : number of students
** n     : number of values per student, same as in t_model
** x     : x[i * n + j], standardized, with x[i * n] = 1 for the bias
** house : the right answers
*/
typedef struct s_set
{
	size_t	m;
	size_t	n;
	double	*x;
	size_t	*house;
}	t_set;

/* model.c */
void	model_init(t_model *m, const t_table *t);
void	model_free(t_model *m);

/* train_set.c */
t_set	set_build(const t_table *t, const t_model *m);
void	set_free(t_set *s);
double	set_accuracy(const t_set *s, const double *theta, size_t n_houses);

/* descent.c */
double	dot(const double *a, const double *b, size_t n);
double	cost(const t_set *s, size_t house, const double *theta);
void	train(const t_set *s, size_t house, double *theta);

/* weights.c */
void	weights_save(const t_table *t, const t_model *m);
t_table	weights_load(const char *path);
size_t	*weights_columns(const t_table *w, const t_table *t);

#endif
