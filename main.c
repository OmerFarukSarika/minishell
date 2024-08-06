/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 23:21:42 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/06 20:30:18 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <signal.h>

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

void	ponzi_function(t_minishell *mini)
{
	t_env	*temp;

	temp = NULL;
	if (mini->line[0] == 'e' && mini->line[1] == 'n' && mini->line[2] == 'v')
	{
		temp = mini->first_env;
		while (temp->next)
		{
			printf("%s=%s\n", temp->name, temp->value);
			temp = temp->next;
		}
		printf("%s=%s\n", temp->name, temp->name);
	}
	if (mini->line[0] == 'p' && mini->line[1] == 'i' && mini->line[2] == 'd')
	{
		printf("PID: %d\n", mini->pid);
	}
}

int	main(int ac, char **av, char **env)
{
	//t_token		*temp;
	t_minishell	*mini;

/* 	int fd = open("omer", O_RDONLY);
	printf("%d\n", fd);
	close(fd);
	printf("%d\n", open("omer", O_RDONLY));
	
return 1; */
	(void)av;
	if (ac != 1)
		ft_error(-1);
	mini = s_malloc(NULL, 1, sizeof(t_minishell));
	env_list(env, mini);
	load_history();
	mini->status = 0;
	while (1)
	{
		fd_cleanup(mini);
		mini->line = readline(MY_MINI_NAME);
		line_add(mini);
		//!ponzi_function(mini);
		if (mini->line && *(mini->line))
		{
			add_history(mini->line);
			save_history();
	 	}
		if ((!mini->line || !mini->line[0]))
		{
			general_free(mini, PROGRAM_FREE, 0);
			//!printf("arif");
			exit(0);
		}
		else
		{
			if (general_check(mini))
				continue;
			lexer(mini);

																																																																															/* temp = mini->last_cmd;
																																																																															write(1, "\n\n\n******* PREV_TRAVEL *******\n\n\n", 32);
																																																																															while (temp)
																																																																															{
																																																																																printf("str 		= %s\n", temp->str);
																																																																																printf("type		= %u\n", temp->type);
																																																																																printf("status		= %u\n", temp->status);
																																																																																printf("fd_input	= %u\n", temp->fd[0]);
																																																																																printf("fd_output	= %u\n", temp->fd[1]);
																																																																																printf("\n");
																																																																																temp = temp->prev;
																																																																															}
																																																																															exit(0); */
			expander(mini);
				//temp = mini->first_cmd;
			/* write(1, "\n\n\n*******BEFORE*******\n\n\n", 26);
			while (temp)
			{
				printf("str 		= %s\n", temp->str);
				printf("type		= %u\n", temp->type);
				printf("status		= %u\n", temp->status);
				printf("fd_input	= %u\n", temp->fd[0]);
				printf("fd_output	= %u\n", temp->fd[1]);
				printf("\n");
				temp = temp->next;
			} */
			edit_list(mini);
			if (parser(mini))
				continue;
			/* temp = mini->first_cmd;
			write(1, "EXECUTOR START\n", 16);
			while (temp)
			{
				printf("str 		= %s\n", temp->str);
				printf("type		= %u\n", temp->type);
				printf("status		= %u\n", temp->status);
				printf("fd_input	= %u\n", temp->fd[0]);
				printf("fd_output	= %u\n", temp->fd[1]);
				printf("\n");
				temp = temp->next;
			} */
			executor(mini);
																																																																																																					/*
																																																																																																					! cat1 | cat2 | dört beş kere gir sonra echo arif ---> Segmentation fault: 11 ilerde sorun çıkarabilir.
																																																																																																					if (mini->first_pipe)
																																																																																																					{
																																																																																																						temp = mini->first_pipe;
																																																																																																						write(1, "mini->first_pipe dolu\n", 23);
																																																																																																					}
																																																																																																					else
																																																																																																						write(1, "mini->first_pipe boş\n", 23);
																																																																																																							write(1, "\n\n\n*******PIPE!*******\n\n\n", 26);
																																																																																																							while (temp)
																																																																																																							{
																																																																																																								printf("str 		= %s\n", temp->str);
																																																																																																								printf("fd_input	= %u\n", temp->fd_input);
																																																																																																								printf("fd_output	= %u\n", temp->fd_output);
																																																																																																								printf("\n");
																																																																																																								temp = temp->pipe_next;
																																																																																																							}
																																																																																																					if (mini->first_cmd)
																																																																																																						temp = mini->first_command;
																																																																																																							write(1, "\n\n\n*******CMD*******\n\n\n", 24);
																																																																																																							while (temp)
																																																																																																							{
																																																																																																								printf("str 		= %s\n", temp->str);
																																																																																																								printf("fd_input	= %u\n", temp->fd_input);
																																																																																																								printf("fd_output	= %u\n", temp->fd_output);
																																																																																																								printf("\n");
																																																																																																								temp = temp->cmd_next;
																																																																																																							}
																																																																																																							*/
			/* temp = mini->first_cmd;
			write(1, "\n\n\n*******AFTER*******\n\n\n", 26);
			while (temp)
			{
				printf("str 		= %s\n", temp->str);
				printf("type		= %u\n", temp->type);
				printf("status		= %u\n", temp->status);
				printf("fd_input	= %u\n", temp->fd[0]);
				printf("fd_output	= %u\n", temp->fd[1]);
				printf("\n");
				temp = temp->next; 
			} */
		}
		general_free(mini, LINE_FREE, 0);
		add_history(mini->line);
	}
}
