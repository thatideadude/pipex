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
	int i = 0;
	char quote = 0;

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
	{
		while (str[i] && !is_space(str[i]))
			i++;
	}
	return i;
}

char *create_string(char *str)
{
	int i = 0, j = 0, len;
	char quote = 0;
	char *new;

	len = word_len(str);
	while (is_space(str[i]))
		i++;
	if (is_quote(str[i]))
	{
		quote = str[i++];
		new = malloc(len); // exclude opening and closing quote
		if (!new)
			return NULL;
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
	int i = 0, count = 0;
	char quote;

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
	char **strings;
	int i = 0, j = 0;

	strings = malloc(sizeof(char *) * (word_count(str) + 1));
	if (!strings)
		return NULL;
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
	strings[i] = NULL;
	return strings;
}
/*
int main(int argc, char **argv)
{
	if (argc != 2)
	{
		printf("Usage: %s 'your input'\n", argv[0]);
		return 1;
	}

	char **strings = ft_split_quotes(argv[1]);
	if (!strings)
		return 1;

	for (int i = 0; strings[i]; i++)
	{
		printf("[%s]\n", strings[i]);
		free(strings[i]);
	}
	free(strings);
	return 0;
}
*/
