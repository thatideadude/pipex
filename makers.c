#include "pipex.h"

int	create_child_process(t_vars *vars, char **envp, int i)
{
	int	fd[2];
	int	pid;

	if (!fork_process(vars, fd, &pid, i))
		return (0);
	if (!pid)
	{
		if (vars->cmd_paths[i])
		{
			execve(vars->cmd_paths[i], vars->cmd_args[i], envp);
			free_struct(vars);
			exit(127);
		}
		else
		{
			free_struct(vars);
			exit(127);
		}
	}
	else
	{
		close(fd[1]);
		close(fd[0]);
	}
	return (1);
}

int	fork_process(t_vars *vars, int fd[2], int *pid, int i)
{
	if (pipe(fd) < 0)
		return (0);
	*pid = fork();
	if (*pid < 0)
	{
		close(fd[1]);
		close(fd[0]);
		return (0);
	}
	if (vars->in_fd == -1)
    	vars->in_fd = open("/dev/null", O_RDONLY);
	if (*pid == 0)
	{
		if (!i)
			dup2(vars->in_fd, STDIN_FILENO);
		if (i == vars->cmd_count - 1)
			dup2(vars->out_fd, STDOUT_FILENO);
		else
			dup2(fd[1], STDOUT_FILENO);
	}
	else
		dup2(fd[0], STDIN_FILENO);
	return (1);
}
