/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   svg_util.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 01:44:19 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/23 01:44:19 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "svg.h"
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

const char	*svg_color(size_t house)
{
	static const char	*color[6] = {
		"#ae0001", "#e0a800", "#1f5fbf", "#1a7a45", "#7b3fa0", "#555555"};

	return (color[house % 6]);
}

/* Opens the file in the desktop viewer, unless DSLR_NO_OPEN is set. */
void	svg_show(const char *path)
{
	pid_t	pid;

	printf("Plot written to %s\n", path);
	fflush(stdout);
	if (getenv("DSLR_NO_OPEN") || !getenv("DISPLAY"))
		return ;
	pid = fork();
	if (pid == 0)
	{
		execlp("xdg-open", "xdg-open", path, (char *) NULL);
		_exit(127);
	}
	if (pid > 0)
		waitpid(pid, NULL, 0);
}
