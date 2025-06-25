#include "pipex.h"

int	count_words(char *str, char sep)
{
	int	i;
	int	words;

	i = 0;
	words = 0;
	while (str[i])
	{
		while (str[i] == sep)
			++i;
		if (str[i])
			++words;
		while (str[i] != sep && str[i])
			++i;
	}
	return (words);
}

char	*make_string(char *str, char sep)
{
	int		i;
	int		j;
	char	*new;

	i = 0;
	while (str[i] != sep && str[i])
		++i;
	new = malloc(i + 1);
	j = -1;
	while (++j < i)
		new[j] = str[j];
	new[j] = 0;
	return (new);
}

char	**ft_split(char *str, char sep)
{
	char	**strings;
	int		i;
	int		j;

	strings = malloc(sizeof(char *) * (count_words(str, sep) + 1));
	if (!strings)
		return (strings);
	i = 0;
	j = 0;
	while (i < count_words(str, sep))
	{
		while (str[j] == sep)
			++j;
		strings[i++] = make_string(&str[j], sep);
		while (str[j] != sep && str[j])
			++j;
	}
	strings[i] = 0;
	return (strings);
}
