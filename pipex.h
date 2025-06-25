#ifndef PIPEX_H
# define PIPEX_H

# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/wait.h>
# include <stdio.h>
# include <fcntl.h>
# include <errno.h>

# define BUFFER_SIZE 4096

typedef struct s_vars
{
	int		in_fd;
	int		out_fd;
	int		here_doc;
	int		invalid_infile;
	char	**cmd_paths;
	char	***cmd_args;
	int		cmd_count;
	char	*full_path;
	int		status;
}	t_vars;

void	start_vars(t_vars *vars);
int		check_args(char **argv, int argc, t_vars* vars);
int		check_paths(t_vars *vars, char **envp, char **argv, int argc);
int		check_cmd_args(t_vars *vars, int argc, char **argv);
int		open_infile(t_vars *vars, char **argv);
int		open_outfile(t_vars *vars, char **argv, int argc);
int		get_next_line(char **str, int fd, char l);
void	read_here_doc(char *limiter);
char	*find_path(char **envp, char *cmd);
char	*get_envpath(char *str, char **envp);
char	**get_paths(char **envp);
int		ft_strncmp(char *s1, char *s2, int n);
int		ft_strlen(char *str);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_substr(char *str, int start, int len);
char	*ft_strchr(char *str, char c);
int		ft_write(int fd, char *str, int error);
void	print_strs(char *s1, char *s2);
char	**ft_split(char *str, char sep);
int		create_child_process(t_vars *vars, char **envp, int i);
int		fork_process(t_vars *vars, int fd[2], int *pid, int i);
void	ft_free(char **array, int n);
void	ft_free_tabs(char ***tab, int n);
void	free_struct(t_vars *vars);


#endif
