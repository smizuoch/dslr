/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   optim.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 02:21:35 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 02:21:35 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logreg.h"
#include <stdint.h>
#include <string.h>

/*
** batch     : every student at each step (mandatory part)
** sgd       : one student at each step
** minibatch : 32 students at each step
** adam      : same, with a step size adapted to each weight
*/
t_optim	optim_find(const char *name)
{
	static const t_optim	optim[4] = {
	{"batch", SIZE_MAX, 3000, 0.5, 0, false},
	{"sgd", 1, 50, 0.05, 0.1, false},
	{"minibatch", 32, 100, 0.5, 0.02, false},
	{"adam", 32, 50, 0.02, 0.1, true}};
	size_t					i;

	i = 0;
	while (i < 4)
	{
		if (!strcmp(optim[i].name, name))
			return (optim[i]);
		i++;
	}
	die(name, "unknown optimizer (batch, sgd, minibatch or adam)");
	return (optim[0]);
}
