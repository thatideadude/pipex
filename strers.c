#include "pipex.h"

int	ft_write(int fd, char *str, int error)
{
	while (str && *str)
		write(fd, str++, 1);
	return (error);
}

char	*ft_strchr(char *str, char c)
{
	int	i;

	if (!str)
		return (str);
	if (!c)
		return (&str[ft_strlen(str)]);
	i = -1;
	while (++i < ft_strlen(str))
		if (str[i] == c)
			return (&str[i]);
	return (0);
}

int	ft_strncmp(char *s1, char *s2, int n)
{
	int	i;

	i = 0;
	if (n <= 0)
		return (0);
	while (s1[i] && s1[i] == s2[i] && i < n - 1)
		++i;
	return (s1[i] - s2[i]);
}

int	ft_strlen(char *str)
{
	char	*start;

	start = str;
	while (str && *str)
		++str;
	return (str - start);
}

char	*ft_substr(char *str, int start, int len)
{
	int		i;
	char	*new;

	if (!str)
		return (0);
	if (ft_strlen(str) <= start)
	{
		new = malloc(1);
		if (!new)
			return (NULL);
		new[0] = 0;
		return (new);
	}
	if (ft_strlen(str) < len + start)
		new = malloc(ft_strlen(str) - start + 1);
	else
		new = malloc(len + 1);
	if (!new)
		return (new);
	i = -1;
	while (str[start + ++i] && i < len)
		new[i] = str[start + i];
	new[i] = 0;
	return (new);
}
char	*ft_strjoin(char *s1, char *s2)
{
	char	*new;
	int		i;

	if (!s1 || !s2)
		return (0);
	new = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!new)
		return (new);
	i = 0;
	while (*s1)
		new[i++] = *s1++;
	while (*s2)
		new[i++] = *s2++;
	new[i] = 0;
	return (new);
}

void	print_strs(char *s1, char *s2)
{
	ft_write(2, s1, 1);
	ft_write(2, s2, 1);
}
