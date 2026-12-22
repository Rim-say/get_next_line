/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ral-saye <ral-saye@student.42beirut.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 13:31:28 by ral-saye          #+#    #+#             */
/*   Updated: 2026/12/22 13:31:29 by ral-saye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char *join_and_free(char *saved, char *temp)
{
    char *new;
    new = ft_strjoin(saved, temp);
    free(saved);
    return (new);
}

char *free_both(char *a, char *b)
{
    free(a);
    free(b);
    return (NULL);
}

static char *read_and_store(int fd, char *saved){
    char *temp;
    int n;

    n = 1;
    temp = malloc(BUFFER_SIZE + 1);
    if (!temp)
        return (free_both(saved, NULL));
    while (!(ft_strchr(saved, '\n')) && n > 0){
        n = read(fd, temp, BUFFER_SIZE);
        if(n == -1)
            return (free_both(saved, temp));

        temp[n] = '\0';
        saved = join_and_free(saved, temp);
        if (!saved)
            return(free_both(temp, NULL));
    }
    free(temp);
    return (saved);
}

char *extract_line(char *saved)
{
    int i = 0;
    char *new;
    while (saved[i] && saved[i] != '\n')
        i++;
    return (ft_substr(saved, 0, i + (saved[i] == '\n')));
}

char *update_saved(char *saved)
{
    char *new;
    if (!ft_strchr(saved, '\n'))
    {
        free(saved);
        return (NULL);
    }
    new = ft_substr(saved, ft_strchr(saved, '\n') - saved + 1, ft_strlen(saved));
    if (!new)
        return (NULL);
    free(saved);
    return (new);
}

char *get_next_line(int fd)
{
    static char *saved;
    char *line;
    if (fd < 0 || BUFFER_SIZE <=0)
        return (NULL);
    saved = read_and_store(fd, saved);
    if (!saved)
        return (NULL);
    line = extract_line(saved);
    if (!line)
        return (NULL);
    saved = update_saved(saved);
    return (line);
}
