/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kayoshid <kayoshid@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 10:31:22 by kayoshid          #+#    #+#             */
/*   Updated: 2026/02/25 10:31:23 by kayoshid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "bsq.h"

static int	ft_isdigit(char c)
{
	return (c >= '0' && c <= '9');
}

static int	count_lines(char *s)
{
	int	count;

	count = 0;
	while (*s)
	{
		if (*s == '\n')
			count++;
		s++;
	}
	return (count);
}

static int	parse_header(char *line, t_map *map)
{
	int	i;
	int	rows;

	i = 0;
	rows = 0;
	if (!ft_isdigit(line[i]))
		return (0);
	while (ft_isdigit(line[i]))
	{
		rows = rows * 10 + (line[i] - '0');
		i++;
	}
	if (rows <= 0 || !line[i] || !line[i + 1] || !line[i + 2])
		return (0);
	map->empty = line[i];
	map->obstacle = line[i + 1];
	map->full = line[i + 2];
	if (map->empty == map->obstacle || map->empty == map->full
		|| map->obstacle == map->full)
		return (0);
	if (ft_isdigit(map->empty) || ft_isdigit(map->obstacle)
		|| ft_isdigit(map->full))
		return (0);
	map->rows = rows;
	return (1);
}

t_map	*parse_map(char *content)
{
	t_map	*map;
	int		expected_lines;

	map = malloc(sizeof(t_map));
	if (!map)
		return (NULL);
	if (!parse_header(content, map))
	{
		free(map);
		return (NULL);
	}
	expected_lines = count_lines(content);
	if (expected_lines - 1 != map->rows && expected_lines != map->rows)
	{
		free(map);
		return (NULL);
	}
	map->grid = build_grid(content, map);
	if (!map->grid)
	{
		free(map);
		return (NULL);
	}
	map->dp = NULL;
	return (map);
}

void	free_map(t_map *map)
{
	int	i;

	if (!map)
		return ;
	if (map->grid)
	{
		i = 0;
		while (i < map->rows)
			free(map->grid[i++]);
		free(map->grid);
	}
	if (map->dp)
	{
		i = 0;
		while (i < map->rows)
			free(map->dp[i++]);
		free(map->dp);
	}
	free(map);
}
