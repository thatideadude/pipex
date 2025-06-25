#include "pipex.h"

void	start_vars(t_vars *vars)
{
	vars->in_fd = -1;
	vars->out_fd = -1;
	vars->here_doc = 0;
	vars->invalid_infile = 0;
	vars->cmd_paths = 0;
	vars->cmd_args = 0;
	vars->cmd_count = 0;
	vars->status = 0;
}	
