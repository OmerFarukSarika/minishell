/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   history.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/14 12:07:06 by osarikay          #+#    #+#             */
/*   Updated: 2024/07/14 12:07:52 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/history.h>
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define HISTORY_FILE ".custom_history"

void	load_history(void)
{
	char	*home;
	char	history_path[1024];

	home = getenv("HOME");
	if (!home)
		return ;
	snprintf(history_path, sizeof(history_path), "%s/%s", home, HISTORY_FILE);
	read_history(history_path);
}

void	save_history(void)
{
	char	*home;
	char	history_path[1024];

	home = getenv("HOME");
	if (!home)
		return ;
	snprintf(history_path, sizeof(history_path), "%s/%s", home, HISTORY_FILE);
	write_history(history_path);
}

char	*rl_custom_function(const char *prompt)
{
	char	*line;

	line = readline(prompt);
	if (line && *line)
	{
		add_history(line);
		save_history();
	}
	return (line);
}

int	main(void)
{
	char	*line;

	load_history();
	while ((line = rl_custom_function("Komut: ")) != NULL)
	{
		if (strcmp(line, "exit") == 0)
		{
			free(line);
			break ;
		}
		if (strcmp(line, "") == 0)
		{
			printf("Yukarı ok: Önceki komut\n");
			printf("Aşağı ok: Sonraki komut\n");
		}
		else
		{
			printf("Girilen komut: %s\n", line);
		}
		free(line);
	}
	printf("Program sonlandı.\n");
	save_history();
	return (0);
}
