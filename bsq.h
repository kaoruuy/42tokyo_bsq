#ifndef BSQ_H
# define BSQ_H

typedef struct s_map
{
	int		rows;
	int		cols;
	char	empty;
	char	obstacle;
	char	full;
	char	**grid;
	int		**dp;
}	t_map;

char	*read_file(int fd);
t_map	*parse_map(char *content);
void	free_map(t_map *map);
char	**build_grid(char *content, t_map *map);
void	free_partial(char **grid, int r);
int		solve(t_map *map);
void	print_map(t_map *map);

#endif
