#include "pipex.h"

int	get_next_line(char **str, int fd, char l)
{
	char	*buffer;
	char	c;
	int		i;

	i = 0;
	if (fd < 0)
		return (-1);
	buffer = malloc(BUFFER_SIZE);
	if (!buffer)
		return (-1);
	while (read(fd, &c, 1) > 0 && c != l && i < BUFFER_SIZE - 2)
		buffer[i++] = c;
	buffer[i++] = '\n';
	buffer[i] = 0;
	*str = buffer;
	return (i);
}

void	read_here_doc(char *limiter)
{
	int		fd;
	char	*buffer;


	fd = open("here_doc", O_RDWR | O_CREAT, 0644);
	write(1, "> ", 2);
	while (fd && get_next_line(&buffer, STDIN_FILENO, '\n'))
	{
		if (!ft_strncmp(buffer, limiter, ft_strlen(limiter) - 1)
			&& ft_strlen(buffer) == ft_strlen(limiter) + 1)
		{
			free(buffer);
			break ;
		}
		write(fd, buffer, ft_strlen(buffer));
		free(buffer);
		write(1, "> ", 2);
	}
	close (fd);
}
