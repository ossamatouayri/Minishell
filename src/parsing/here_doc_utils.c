/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 17:44:59 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/04 09:27:23 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_expand_inside(char *delimiter)
{
	int	i;

	i = 0;
	while (delimiter[i])
	{
		if (delimiter[i] == '\'' || delimiter[i] == '\"')
			return (0);
		i++;
	}
	return (1);
}

int	count_len_atfer_expand_here_doc(char *str)
{
	int	i;
	int	len;
	int	variable;

	i = 0;
	variable = 0;
	len = 0;
	while (str[i])
	{
		if (str[i] == '$' && str[i + 1] != '$')
		{
			variable = count_variable_len(str + i);
			len += variable;
			i += count_key(str + i + 1) + 1;
		}
		else
		{
			len++;
			i++;
		}
	}
	return (len);
}

void	heredoce_promt(char *delimiter, char *new, int fd)
{
	char	*line;
	char	*line_ex;

	while (1)
	{
		line = readline("> ");
		if (!line || !ft_strcmp(line, new))
			ft_error(NULL, 0, 1);
		if (!is_allspaces(line))
			add_history(line);
		if (!check_expand_inside(delimiter))
			ft_putendl_fd(line, fd);
		else
		{
			line_ex = change_value_expand_here_doc(line);
			ft_putendl_fd(line_ex, fd);
		}
		free(line);
	}
}

static char	*generate_file_name(void)
{
	char		*file_name;
	static int	id = 0;

	while (1)
	{
		file_name = ft_strjoin("/tmp/_bufferfile_", ft_itoa(id));
		if (access(file_name, F_OK) == FAILURE)
			return (file_name);
		id++;
	}
}

int	tmp_file(void)
{
	char	*file_name;
	int		fd;

	file_name = generate_file_name();
	fd = open(file_name, O_RDWR | O_CREAT | O_EXCL, 0600);
	return (fd);
}
