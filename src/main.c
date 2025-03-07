/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/03/07 13:34:13 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int main (int ac, char **av, char **envp)
{
	(void)ac;
	(void)av;
	(void)envp;
	t_list *list;
	(void)list;
	while (1)
	{
		char *lines = readline("minishell> ");
		if (!lines)
		{
			exit(EXIT_SUCCESS);
		}

	}
}
