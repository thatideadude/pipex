#include "pipex.h"

void	ft_free(char **tab, int n)
{
	int	i;

	i = -1;
	if (n < 0)
		while (tab && tab[++i])
			free(tab[i]);
	else
		while (++i < n && tab && tab[i])
			free(tab[i]);
	free(tab);
}

void	ft_free_tabs(char ***tab, int n)
{
	int	i;

	i = -1;
	if (tab && n == -1)
		while (tab[++i])
			ft_free(tab[i], -1);
	else
		while (tab && ++i < n)
			if (tab[i])
				ft_free(tab[i], -1);
	free(tab);
}

void	free_struct(t_vars *vars)
{
	//int status;

	//status = vars->status;
	if (vars->here_doc)
		unlink("here_doc");
	if (vars->cmd_args)
		ft_free_tabs(vars->cmd_args, vars->cmd_count);
	if (vars->cmd_paths)
		ft_free(vars->cmd_paths, vars->cmd_count);
	if (vars->out_fd > -1)
		close(vars->out_fd);
	if (vars->in_fd > -1)
		close(vars->in_fd);
	free(vars);
	//if (status)
	//	exit(1);
}
