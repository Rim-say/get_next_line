/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-saye <ral-saye@student.42beirut.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 14:31:26 by ral-saye          #+#    #+#             */
/*   Updated: 2026/12/24 17:28:53 by ral-saye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*join_and_free(char *saved, char *temp)
{
	char	*new;

	new = ft_strjoin(saved, temp);
	free(saved);
	return (new);
}

static char	*read_and_store(int fd, char *saved)
{
	char	*temp;
	int		n;

	n = 1;
	temp = malloc(BUFFER_SIZE + 1);
	if (!temp)
		return (free_both(saved, NULL));
	while (!(ft_strchr(saved, '\n')) && n > 0)
	{
		n = read(fd, temp, BUFFER_SIZE);
		if (n == -1)
			return (free_both(saved, temp));
		if (n == 0)
			break ;
		temp[n] = '\0';
		saved = join_and_free(saved, temp);
		if (!saved)
			return (free_both(temp, NULL));
	}
	free(temp);
	return (saved);
}

char	*extract_line(char *saved)
{
	int		i;

	i = 0;
	while (saved[i] && saved[i] != '\n')
		i++;
	return (ft_substr(saved, 0, i + (saved[i] == '\n')));
}

char	*update_saved(char *saved)
{
	char	*nl;
	char	*new;

	nl = ft_strchr(saved, '\n');
	new = NULL;
	if (nl && nl[1])
		new = ft_substr(saved, nl - saved + 1, ft_strlen(nl + 1));
	free(saved);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*saved[1024];
	char		*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	saved[fd] = read_and_store(fd, saved[fd]);
	if (!saved[fd])
		return (NULL);
	line = extract_line(saved[fd]);
	if (!line)
	{
		free(saved[fd]);
		saved[fd] = NULL;
		return (NULL);
	}
	saved[fd] = update_saved(saved[fd]);
	return (line);
}
