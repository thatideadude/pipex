#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	int		i;
	int		status;
	t_vars	*vars;
	
	status = 0;
	if (argc < 5 || !argv[1][0] || !argv[2][0] || !argv[3][0] || !argv[4][0])
		return (ft_write(1, "Invalid args.\n", 1), 1);
	vars = malloc(sizeof(t_vars));
	if (!vars)
		return (1);
	start_vars(vars);
	if (!check_paths(vars, envp, argv, argc))
		return (free_struct(vars), exit(1), 3);
	if (!check_cmd_args(vars, argc, argv))
		return (free_struct(vars), ft_write(1, "command not found.\n", 4), exit(1), 4);
	if (!check_args(argv, argc, vars))
		return (free_struct(vars), 2);
	i = -1;
	while (++i < vars->cmd_count)
		if (!create_child_process(vars, envp, i))
			return (free_struct(vars), ft_write(1, "Error", 5), 5);
	i = -1;
	while (++i < vars->cmd_count)
	{
		wait(&vars->status);
		if (i == vars->cmd_count - 1)
			status = (vars->status >> 8) & 0xff;
	}
	return (free_struct(vars), exit(status), status);
}
