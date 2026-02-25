/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grid.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kayoshid <kayoshid@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 10:31:11 by kayoshid          #+#    #+#             */
/*   Updated: 2026/02/25 10:31:12 by kayoshid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "bsq.h"

void	free_partial(char **grid, int r)
{
	while (r >= 0)
	{
		free(grid[r]);
		r--;
	}
	free(grid);
}

static int	fill_row(char *ptr, int len, int r, t_map *map)
{
	int	c;

	map->grid[r] = malloc(len + 1);
	if (!map->grid[r])
		return (0);
	c = 0;
	while (c < len)
	{
		if (ptr[c] != map->empty && ptr[c] != map->obstacle)
		{
			free(map->grid[r]);
			return (0);
		}
		map->grid[r][c] = ptr[c];
		c++;
	}
	map->grid[r][len] = '\0';
	return (1);
}

static int	fill_grid(char **grid, char *ptr, t_map *map)
{
	int	r;
	int	len;

	r = 0;
	while (r < map->rows)
	{
		len = 0;
		while (ptr[len] && ptr[len] != '\n')
			len++;
		if (r == 0)
			map->cols = len;
		if (len == 0 || len != map->cols || !fill_row(ptr, len, r, map))
		{
			free_partial(map->grid, r - 1);
			return (0);
		}
		ptr += len + (*(ptr + len) == '\n');
		r++;
	}
	return (1);
}

char	**build_grid(char *content, t_map *map)
{
	char	*ptr;

	map->grid = malloc(sizeof(char *) * map->rows);
	if (!map->grid)
		return (NULL);
	ptr = content;
	while (*ptr && *ptr != '\n')
		ptr++;
	if (*ptr == '\n')
		ptr++;
	if (!fill_grid(map->grid, ptr, map))
		return (NULL);
	return (map->grid);
}
