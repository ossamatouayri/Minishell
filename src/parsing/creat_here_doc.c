// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   creat_here_doc.c                                   :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/05/15 21:46:25 by ostouayr          #+#    #+#             */
// /*   Updated: 2025/05/15 22:06:31 by ostouayr         ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "../../minishell.h"

// int	open_her_doc(char *delimiter)
// {

// }
// void creat_her_docs(t_cmdl **cmds)
// {
// 	t_cmdl *node;

// 	node  = *cmds;
// 	while (node)
// 	{
// 		if (node->token_type == e_heredoc)
// 			node->fd = open_her_doc(node->next->content[0]);
// 		node = node->next;
// 	}
// }
