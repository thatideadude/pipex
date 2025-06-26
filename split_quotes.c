#include "pipex.h"

int is_quote(char c)
{
	return (c == '\'' || c == '"');
}

int is_space(char c)
{
	return (c == '\t' || c == '\n' || c == '\v'
		|| c == '\f' || c == '\r' || c == ' ');
}

int word_len(char *str)
{
	int i;;
	char quote;

	i = 0;
	quote = 0;
	while (str[i] && is_space(str[i]))
		i++;
	if (is_quote(str[i]))
	{
		quote = str[i++];
		while (str[i])
		{
			if (str[i] == '\\' && str[i + 1] == quote)
				i += 2;
			else if (str[i] == quote)
			{
				i++;
				break;
			}
			else
				i++;
		}
	}
	else
		while (str[i] && !is_space(str[i]))
			i++;
	return (i);
}

char *create_string(char *str)
{
	int		i;
	int		j;
	int		len;
	char quote;
	char *new;

	i = 0;
	j = 0;
	len = word_len(str);
	quote = 0;
	while (is_space(str[i]))
		i++;
	if (is_quote(str[i]))
	{
		quote = str[i++];
		new = malloc(len);
		if (!new)
			return (new);
		while (i < len - 1 && str[i])
		{
			if (str[i] == '\\' && str[i + 1] == quote)
				new[j++] = str[++i];
			else
				new[j++] = str[i];
			i++;
		}
	}
	else
	{
		new = malloc(len + 1);
		if (!new)
			return NULL;
		while (i < len && str[i])
			new[j++] = str[i++];
	}
	new[j] = '\0';
	return new;
}

int word_count(char *str)
{
	int		i;
	int		count;
	char quote;

	i = 0;
	count = 0;
	quote = 0;
	while (str[i])
	{
		while (is_space(str[i]))
			i++;
		if (!str[i])
			break;
		count++;
		if (is_quote(str[i]))
		{
			quote = str[i++];
			while (str[i])
			{
				if (str[i] == '\\' && str[i + 1] == quote)
					i += 2;
				else if (str[i] == quote)
				{
					i++;
					break;
				}
				else
					i++;
			}
		}
		else
		{
			while (str[i] && !is_space(str[i]))
				i++;
		}
	}
	return count;
}

char **ft_split_quotes(char *str)
{
	char	**strings;
	int		i;
	int		j;

	i = 0;
	j = 0;
	strings = malloc(sizeof(char *) * (word_count(str) + 1));
	if (!strings)
		return (strings);
	while (str[j])
	{
		while (is_space(str[j]))
			j++;
		if (str[j])
		{
			strings[i++] = create_string(&str[j]);
			j += word_len(&str[j]);
		}
	}
	strings[i] = 0;
	return strings;
}
