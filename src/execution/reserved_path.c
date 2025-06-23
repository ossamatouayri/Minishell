/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reserved_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 13:00:30 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/23 13:09:32 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

char	*use_reserved_path(int is_env_empty)
{
	static int	use_or_not;

	if (is_env_empty != -1)
	use_or_not = is_env_empty;
	if (use_or_not)
		return (\
			"/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin"\
			);
}
