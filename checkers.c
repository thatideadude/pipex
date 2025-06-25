#include "pipex.h"

int	open_infile(t_vars *vars, char **argv)
{
	if (vars->here_doc)
	{
		read_here_doc(argv[2]);
		vars->in_fd = open("here_doc", O_RDONLY);
		return (vars->in_fd);
	}
	if (access(argv[1], F_OK) < 0)
	{
		print_strs("bash: ", argv[1]);
		ft_write(2, ": ", 0);
		if (errno == EACCES)
			ft_write(2, "Permission denied\n", 1);
		else
			ft_write(2, "No such file or directory\n", 1);
		vars->invalid_infile = 1;
		return (-1);
	}
	else
		vars->in_fd = open(argv[1], O_RDONLY);
	return (vars->in_fd);
}

int	open_outfile(t_vars *vars, char **argv, int argc)
{
	if (vars->here_doc)
		vars->out_fd = open(argv[argc - 1], O_RDWR | O_CREAT | O_APPEND, 0644);
	else
		vars->out_fd = open(argv[argc - 1], O_RDWR | O_CREAT | O_TRUNC, 0644);
	if (vars->out_fd < 0)
	{
		ft_write(2, "bash: ", 0);
		ft_write(2, argv[argc - 1], 0);
		ft_write(2, ": ", 0);
		if (errno == EACCES)
			ft_write(2, "Permission denied\n", 1);
		else
			ft_write(2, "No such file or directory\n", 1);
		free_struct(vars);
		exit(1);
		return (0);
	}
	return (vars->out_fd);
}

int	check_args(char **argv, int argc, t_vars *vars)
{
	if ((argv[1] && !ft_strncmp(argv[1], "here_doc", 8)))
		vars->here_doc = 1;
	if (argc < (5 + vars->here_doc))
		return (exit(1), 0);
	open_infile(vars, argv);
	if (open_outfile(vars, argv, argc) < 0)
		return (0);
	vars->cmd_count = argc - vars->here_doc - 3;
	return (1);
}

int	check_paths(t_vars *vars, char **envp, char **argv, int argc)
{
	char	**cmd;
	int		i;

	if (!ft_strncmp(argv[1], "here_doc", 8))
		vars->here_doc = 1;
	vars->cmd_paths = malloc(sizeof(char *) * (argc - 3 - vars->here_doc));
	if (!vars->cmd_paths)
		return (0);
	i = vars->here_doc + 1;
	while (++i < argc - 1)
	{
		cmd = ft_split(argv[i], ' ');
		if (!cmd)
		{
			ft_free(vars->cmd_paths, i - 2 - vars->here_doc);
			vars->cmd_paths = 0;
			return (0);
		}
		vars->cmd_paths[i - 2 - vars->here_doc] = find_path(envp, cmd[0]);
		if (!vars->cmd_paths[i - 2 - vars->here_doc])
			print_strs(*cmd, ": command not found\n");
		ft_free(cmd, -1);
	}
	return (1);
}

int	check_cmd_args(t_vars *vars, int argc, char **argv)
{
	int		i;
	char	**cmd;

	vars->cmd_args = malloc(sizeof(char **) * (argc - vars->here_doc - 2));
	if (!vars->cmd_args)
		return (0);
	i = vars->here_doc + 1;
	while (++i < argc - 1)
	{
		cmd = ft_split(argv[i], ' ');
		if (!cmd)
		{
			ft_free_tabs(vars->cmd_args, vars->cmd_count);
			vars->cmd_args = 0;
			return (0);
		}
		vars->cmd_count++;
		vars->cmd_args[i - vars->here_doc - 2] = cmd;
	}
	return (1);
}

char	*get_envpath(char *str, char **envp)
{
	int	i;

	i = -1;
	while (envp[++i])
		if (!ft_strncmp(str, envp[i], ft_strlen(str))
			&& envp[i][ft_strlen(str)] == '=')
			return (ft_strchr(envp[i], '=') + 1);
	return (0);
}

char	**get_paths(char **envp)
{
	char	*path;

	path = get_envpath("PATH", envp);
	if (!path || !ft_strchr(path, ':'))
		path = "/usr/local/bin:/usr/bin:/bin";
	return (ft_split(path, ':'));
}


char	*find_path(char **envp, char *cmd)
{
	int		i;
	char	**paths;
	char	*path;
	char	*full_path;
	
	if (!access(cmd, F_OK))
		return (ft_strjoin(cmd, ""));
	paths = get_paths(envp);
	if (!paths)
		return (0);
	i = -1;
	while (paths[++i])
	{
		path = ft_strjoin(paths[i], "/");
		if (!path)
			break ;
		full_path = ft_strjoin(path, cmd);
		free(path);
		path = 0;
		if (!full_path)
			break ;
		if (!access(full_path, F_OK))
			return (ft_free(paths, -1), full_path);
		free(full_path);
		full_path = 0;
	}
	return (ft_free(paths, -1), NULL);
}
