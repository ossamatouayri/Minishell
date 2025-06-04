/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/04 19:01:16 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_absolute_path(char *path, char *cmd)
{
	char	*abs_path;
	char	*exe;

	exe = ft_strjoin(path, "/");
	abs_path = ft_strjoin(exe, cmd);
	return (abs_path);
}

char	*validate_cmd(char *cmd)
{
	int		ret;
	int		index;
	char	*paths_line;
	char	**paths;
	char	*absolute_path;

	ret = -1;
	paths_line = get_env_value("PATH");
	if (paths_line == NULL)
		return (ft_error("Error: program not found", 127, 1), NULL);
	paths = ft_split(paths_line, ':');
	index = 0;
	absolute_path = cmd;
	ret = access(cmd, F_OK);
	while (ret == -1 && paths[index] != NULL)
	{
		absolute_path = get_absolute_path(paths[index], cmd);
		ret = access(absolute_path, F_OK);
		index++;
	}
	if (ret == -1)
	{
		ft_error("Error: program not found", 127, 1);
	}
	return (absolute_path);
}

char	**creat_2d_env(t_envp *lst)
{
	char	**env;
	int		idx;
	int		size;
	char	*var;

	size = ft_lstsize_env(g_ob.envlst);
	env = (char **)ft_malloc((size + 1) * 8);
	idx = 0;
	while (lst)
	{
		var = ft_strjoin(lst->key, "=");
		env[idx] = ft_strjoin(var, lst->value);
		lst = lst->next;
		idx++;
	}
	env[idx] = NULL;
	return (env);
}

void	divide_by_pipe(t_tree *tree, t_cmdl **cmdl, t_cmdl *saver, int *found)
{
	int	pcounter;

	pcounter = 0;
	if (!*found)
	{
		(*cmdl) = saver;
		while ((*cmdl))
		{
			if ((*cmdl)->type == e_open)
				pcounter++;
			else if ((*cmdl)->type == e_close)
				pcounter--;
			if (pcounter == 0 && (*cmdl)->type == e_pipe)
			{
				*found = TRUE;
				tree->cmdl = (*cmdl);
			}
			(*cmdl) = (*cmdl)->next;
		}
	}
}
