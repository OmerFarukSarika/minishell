/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   my_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/25 21:31:46 by agungor           #+#    #+#             */
/*   Updated: 2024/08/25 21:58:03 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include "../minishell.h"

char	*my_strdup(const char *s1)
{
	size_t	len;
	char	*my_strdup;

	len = ft_strlen(s1) + 1;
	my_strdup = s_malloc((*get_mini()), len, sizeof(char));
	if (my_strdup)
		ft_strlcpy(my_strdup, s1, len);
	return (my_strdup);
}
