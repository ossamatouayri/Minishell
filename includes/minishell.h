/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:06:35 by ostouayr          #+#    #+#             */
/*   Updated: 2025/03/08 05:35:20 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define TRUE 1
# define FALSE 0
# define EQUAL 0

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "../libft/libft.h"

typedef struct s_cmdl
{
	char			**content;
	char			op;
	struct s_cmdl	*next;
}	t_cmdl;


typedef struct s_builtins
{
	char	*cmd;
	char	*option;
}	t_builtins;

void	b_pwd(void);
void	b_exit(int is_there_stat, int status);
void ft_check_operator(char **cmd_args, int i, char *line);

#endif
