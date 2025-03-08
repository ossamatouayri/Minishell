/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/03/08 18:38:07 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	handdle_builtins(char **cmd_args)
{
	if (ft_strncmp(cmd_args[0], "pwd", 4) == EQUAL)
		b_pwd();
	if (ft_strncmp(cmd_args[0], "exit", 5) == EQUAL)
	{
		if (cmd_args[1] != NULL)
			b_exit(TRUE, ft_atoi(cmd_args[1]));
		else
			b_exit(FALSE, 0);
	}
}
int len_to_operation(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '|' || line[i] == '&')
			return (i);
		if (line[i] == '<' || line[i] == '>')
			return (i);
		i++;
	}
	return (i);
}

int count_operations(char *line)
{
	int i;
	int count;

	i = 0;
	count = 0;
	while (line[i])
	{
		if (line[i] == '|' && line[i + 1] == '|')
		{
			count++;
			i =  i + 2;
		}
		if (line[i] == '&' && line[i + 1] == '&')
		{
			count++;
			i = i + 2;
		}
		if (line[i] == '>' && line[i + 1] == '>')
		{
			count++;
			i =  i+ 2;
		}
		if (line[i] == '<' && line[i + 1] == '<')
		{
			count++;
			i = i + 2;
		}
		if (line[i] == '>' || line[i] == '<')
			count++;
		if (line[i] == '|')
			count++;
		i++;
	}
	return (count); // dont worry about norminet we will fix it later
}

char *split_to_cmd(char *line)
{
	int i;
	char *cmd;
	int len;

	i = 0;
	len = len_to_operation(line);
	cmd = malloc(len + 1);
	while (i < len)
	{
		cmd[i] = line[i];
		i++;
	}
	cmd[i] = '\0';
	return (cmd);
}

// char **split_by_operators(char *line)
// {
// 	char **cmd_args;
// 	int count;
// 	int cmd_count;
// 	int i;
// 	int j;

// 	j = 0;
// 	i = 0;
// 	cmd_count = count_operations(line) + 1;
// 	count = count_operations(line);
// 	cmd_args = malloc((count + cmd_count + 1) * sizeof(char *));
// 	if (!cmd_args)
// 		return (NULL);
// 	while (*line)
// 	{
// 		if (*line == '|' || *line == '&' || *line == '>'|| *line == '<')
// 			ft_add_to_array(cmd_args, i, line);
// 	}
// 	return (cmd_args);
// }

// take a look at split by operators in the libft directory

int	main(int ac, char **av, char **envp)
{
	char	*line;
	//char	**cmd_args;
	t_cmdl	*cmds;
	(void)ac;
	(void)av;
	(void)envp;
	while (1)
	{
		line = readline("minishell$ ");
		if (!line)
		{
			rl_clear_history(); // clear the history
			exit(EXIT_SUCCESS);
		}
		add_history(line); // will make you able to navegate the previous cmds through up and down arrows
		//cmd_args = split_by_operators(line); // this function is used to split the line based on the operators
		cmds = ft_split_by_op(line);

		// int i = 0;
		// while (i < count_operations(line))
		// {
		// 	printf("%s\n", cmds->content[i]);
		// 	i++;
		// }
		printf("%s\n", cmds->content[0]);
		handdle_builtins(cmds->content);
		free(line);
		ft_free_matrix(cmds->content);
	}
	return (0);
}
