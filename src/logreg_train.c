/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logreg_train.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logreg.h"

/* One-vs-all: one independent model per house. */
static void	train_houses(const t_table *t, const t_set *s, t_model *m)
{
	size_t	h;
	double	*theta;
	double	before;

	h = 0;
	while (h < t->n_houses)
	{
		theta = m->theta + h * m->n;
		before = cost(s, h, theta);
		train(s, h, theta);
		printf("  %-12s cost %.4f -> %.4f\n", t->house[h], before,
			cost(s, h, theta));
		h++;
	}
}

int	main(int ac, char **av)
{
	t_table	t;
	t_model	m;
	t_set	s;

	if (ac != 2)
		die("usage", "logreg_train dataset_train.csv");
	t = table_load(av[1]);
	if (t.n_houses < 2)
		die(av[1], "needs at least two houses in \"" HOUSE_COLUMN "\"");
	model_init(&m, &t);
	s = set_build(&t, &m);
	printf("%zu students, %zu features\n", s.m, m.n - 1);
	train_houses(&t, &s, &m);
	printf("Accuracy on the training data: %.2f%%\n",
		100 * set_accuracy(&s, m.theta, t.n_houses));
	weights_save(&t, &m);
	set_free(&s);
	model_free(&m);
	table_free(&t);
	return (0);
}
