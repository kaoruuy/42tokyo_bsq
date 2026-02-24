#include <unistd.h>
#include "bsq.h"

void	print_map(t_map *map)
{
	int	r;
	int	c;

	r = 0;
	while (r < map->rows)
	{
		c = 0;
		while (c < map->cols)
		{
			write(1, &map->grid[r][c], 1);
			c++;
		}
		write(1, "\n", 1);
		r++;
	}
}
