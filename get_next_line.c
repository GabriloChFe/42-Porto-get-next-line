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

static char	*ft_read_stash(int fd, char *stash) //Lee el archivo y acumula datos en stash.
{
	char	*buffer; //recipiente temporal
	int		bytes; //guarda el resultado de read()

	buffer = malloc((size_t)BUFFER_SIZE + 1); //necesitamos espacio para los bytes leídos y un byte adicional para el terminador '\0'
	bytes = 1; //Inicializa bytes en 1 para permitir que comience el bucle.
	if (buffer == NULL)
		bytes = -1;
	while (bytes > 0 && !ft_strchr(stash, SEP)) //Esta condición decide si debemos seguir leyendo del archivo o detenernos.
	// 1. La última lectura haya sido correcta (bytes > 0).
	// 2. Todavía no hayamos encontrado SEP, que representa '\n'.
	{
		bytes = read(fd, buffer, BUFFER_SIZE); //read devuelve un numero que indica cuantos bytes ha leido. Lee como máximo BUFFER_SIZE bytes del archivo identificado por fd.
		if (bytes == -1) //Si read() devuelve -1, salimos del bucle.
			break ;
		buffer[bytes] = '\0'; //Añade el terminador de cadena después del último byte leído. Por ejemplo, si bytes == 4, coloca '\0' en buffer[4].
		stash = ft_strjoin(stash, buffer); //stash: conserva el contenido acumulado de las lecturas anteriores y la actual. Une el contenido anterior de stash con el contenido nuevo de buffer.
		if (stash == NULL) //Si ft_strjoin() no pudo crear la nueva cadena, salimos del bucle.
			break ;
	}
	free(buffer); //Liberamos la memoria temporal que habíamos reservado con malloc().
	if (bytes == -1) //Si hubo un error de lectura o de reserva inicial de memoria, libera stash y devuelve NULL.
	{
		free(stash);
		return (NULL);
	}
	return (stash); //La función libera el buffer temporal y devuelve stash, salvo que haya detectado un error mediante bytes == -1.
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
