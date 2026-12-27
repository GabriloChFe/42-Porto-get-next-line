/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jechavez <jechavez@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 20:32:44 by jechavez          #+#    #+#             */
/*   Updated: 2026/12/23 19:57:24 by jechavez         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_read_stash(int fd, char *stash)
{
	char	*buffer; //recipiente temporal
	int		bytes; //guarda el resultado de read()

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	bytes = 1;
	if (buffer == NULL)
		bytes = -1;
	while (bytes > 0 && !ft_strchr(stash, SEP)) //Esta condición decide si debemos seguir leyendo del archivo o detenernos.
	{
		bytes = read(fd, buffer, BUFFER_SIZE); //read devuelve un numero que indica cuantos bytes ha leido.
		if (bytes == -1)
			break ;
		buffer[bytes] = '\0';
		stash = ft_strjoin(stash, buffer); //stash: conserva el contenido acumulado de las lecturas anteriores y la actual.
		if (stash == NULL)
			break ;
	}
	free(buffer);
	if (bytes == -1)
	{
		free(stash);
		return (NULL);
	}
	return (stash);
}

static char	*ft_get_line(char *stash)
{
	int	i;

	if (stash == NULL || stash[0] == '\0')
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != SEP)
		i++;
	if (stash[i] == SEP)
		i++;
	return (ft_substr(stash, 0, i));
}

static char	*ft_new_stash(char *stash)
{
	int		i;
	char	*new;

	i = 0;
	while (stash[i] && stash[i] != SEP)
		i++;
	if (stash[i] != SEP || stash[i + 1] == '\0')
	{
		free(stash);
		return (NULL);
	}
	new = ft_substr(stash, i + 1, ft_strlen(stash) - i - 1);
	free(stash);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	int			has_rest;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_read_stash(fd, stash);
	if (stash == NULL)
		return (NULL);
	line = ft_get_line(stash);
	if (line == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	has_rest = (stash[ft_strlen(line)] != '\0');
	stash = ft_new_stash(stash);
	if (has_rest && stash == NULL)
	{
		free(line);
		return (NULL);
	}
	return (line);
}
