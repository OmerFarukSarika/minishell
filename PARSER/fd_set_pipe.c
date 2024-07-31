/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd_set_pipe.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/27 17:07:26 by agungor           #+#    #+#             */
/*   Updated: 2024/07/31 19:11:22 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


/*
!	Bu örnekte herhangi bir dosya oluşmadı.
*	bash-3.2$ cat < nasıl > TEST/nasıl_cıktı
*	bash: nasıl: No such file or director

!	Burada ise TEST klasörünün altında "nasıl_cıktı" adında bir dosya oluştuş.
*	bash-3.2$ cat  > TEST/nasıl_cıktı < nasıl
*	bash: nasıl: No such file or directory

!	Bu örnekte herhangi bir dosya oluşmadı.
*	bash-3.2$ cat < nasıl > TEST/nasıl_cıktı < error.c 
*	bash: nasıl: No such file or directory
*/

void	creat_fd_pipe_function(t_token **cmd)
{
	if (pipe((*cmd)->fd) == -1)
		perror("pipe");
}

//! alanlarını ayırmak gerekebilir... haricen node copyası oluşturarak yapılabilir.

static void setup_pipe_node_fds(t_minishell *mini)
{
	static	int i;
	
	t_cmd	*cmd;
	t_pipe	*pipe;

	pipe = mini->first_pipe;
	if (mini->first_command)
		cmd = mini->first_command;
	else
		return ;
	while (pipe && pipe->token)			//! komut kadar dönmek çok daha mantıklı çünkü edit_type_redirection fonksiyonunda son filitreleme işlemi yapılırken elimizdeki tüm WORD ve SPACE WORD ifadelerinin CMD ye dönüşmesini sağlayan flag sadece yeni bir PIPE 'a geçince gerçekleşmektedir.
	{
		creat_fd_pipe_function(&(pipe->token));
		printf("pipe[0] = %d | pipe[1] = %d\n", pipe->token->fd[0], pipe->token->fd[1]);
		if (cmd && cmd->token)
			cmd->token->fd[1] = pipe->token->fd[0];
		if (cmd->next && cmd->next->token)
		{	
			cmd->next->token->fd[0] = pipe->token->fd[1];
			cmd = cmd->next;
		}
		/* write(1, "\n\n\n*******PIPE*******\n\n\n", 24);
		printf("str 		= %s\n", pipe->token->str);
		printf("fd_input	= %u\n", pipe->token->fd[0]);
		printf("fd_output	= %u\n", pipe->token->fd[1]);
		printf("\n");*/
		printf("%d.tur\n", ++i); 
		pipe = pipe->next;
	/* 	if (pipe->next)
		else
			break; */
	}
	
}

static void set_default_node_fds(t_token *node)
{
	while (node)
	{
		node->fd[0] = STDIN_FILENO;		//! her fd_input = 0 olarak ayarlanıyor.
		node->fd[1] = STDOUT_FILENO;		//! her node_out = 1 olarak ayarlanıyor. // appand durumunda yeni bir case olmalı
		node = node->next;
	}
}

int	determine_fd_of_nodes(t_minishell *mini)
{
	set_default_node_fds(mini->first_cmd);
	setup_pipe_node_fds(mini);
	if (setup_redirection_fds(mini->first_cmd, 0, 1))
		return (-1);
	return (0);
}







































/* if (cmd == mini->first_command)
	cmd->next->token->fd_input = pipe->token->fd_input; */

	
	/* while (node1)
	{
		if (node2 && node2->cmd_next)
			node2->fd_output = node1->fd_output;
		if (node2->cmd_next)
			node2->cmd_next->fd_input = node1->fd_input; */
	/* 	if (node2)
		creat_fd_pipe_function(&node1);
		if (node2 && !node1->pipe_prev)
			node2->fd_output = node1->fd_output;								//! pipe yazma ucuna atadık.
		else if (node2 && node1->pipe_next && node1->pipe_prev)
		{
			node2->	
		}
		node1 = node1->pipe_next; */





/* 









	
	if (node->type == PIPE)		//! sadece PIPE için üretilen fdler CMD ye aktarılmalıdır.
	{
		creat_fd_pipe_function(&node);
		if (!prev_cmd && cmd)					// ilk pipe olduğunu anlarım
		{
			write(1, "IF SARTINA GIRDI\n", 17);
			//! DEFAULT olarak cmd->fd_output = 0 'dır. Bu yüzden tekrar tanımlamaya gerek yok
			printf("node->fd_output = %d\n", node->fd_output);
			(*cmd)->fd_output = node->fd_output;
 			printf("cmd->str = %s\n", cmd->str);
			printf("cmd->fd_output = %d\n", cmd->fd_output);
		}
		else if (prev_cmd && cmd)
		{
			//write(1, "ELSE IF SARTINA GIRDI\n", 22);
			(*cmd)->fd_input = temp_pipe->fd_input;
			(*cmd)->fd_output = node->fd_output;
		}
	}
	else if (node->type == D_LESS)
	{
		write(1, "2.CASE GIRDI\n", 13);
		creat_fd_pipe_function(&node);
	}
		
} */

// sadece pipes fd belirlediğimiz yer bunları pipe nodularına atayıp cmd içinde aktif etmeliyiz.















/* 
			t_token *temp = mini->first_cmd;
			write(1, "\n\n\n*******PARSER_START*******\n\n\n", 33);
			while (temp)
			{
				printf("str 		= %s\n", temp->str);
				printf("fd_input	= %u\n", temp->fd_input);
				printf("fd_output	= %u\n", temp->fd_output);
				printf("\n");
				temp = temp->next;
			}
*/
