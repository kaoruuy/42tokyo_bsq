/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kayoshid <kayoshid@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 10:31:14 by kayoshid          #+#    #+#             */
/*   Updated: 2026/02/25 10:31:15 by kayoshid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include "bsq.h"

static void	process(int fd, int print_newline)
{
	char	*content;
	t_map	*map;

	if (print_newline)
		write(1, "\n", 1);
	content = read_file(fd);
	if (!content)
	{
		write(1, "map error\n", 10);
		return ;
	}
	map = parse_map(content);
	free(content);
	if (!map)
	{
		write(1, "map error\n", 10);
		return ;
	}
	solve(map);
	print_map(map);
	free_map(map);
}

int	main(int argc, char **argv)
{
	int	fd;
	int	i;

	if (argc == 1)
	{
		process(0, 0);
		return (0);
	}
	i = 1;
	while (i < argc)
	{
		fd = open(argv[i], O_RDONLY);
		if (fd < 0)
			write(1, "map error\n", 10);
		else
		{
			process(fd, i > 1);
			close(fd);
		}
		i++;
	}
	return (0);
}
