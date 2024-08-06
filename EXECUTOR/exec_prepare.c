/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_prepare.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 20:24:50 by agungor           #+#    #+#             */
/*   Updated: 2024/08/06 20:28:21 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//!	double pointer ifadesinin argvlerinin herbiri için alanın tahsisi yapılmayıp linked list üzerindeki alan kullanılabilir.
//! fakat double pointer freelenirken içerisindeki alanların freelenmemesi gerekmektedir.
//* diğer çözüm ise ft_strdup ile alan açıp double pointer freelemesi gerekmektedir.



/* 
	*	girilen command single ve builtinse main process ile çalışmalı.
	*	builtinler main process ile çalışmalı. 
	*	builtinler main process ile çalışmalı.


	!	bash-3.2$ cd TEST/ | pwd
	!	/Users/agungor/Desktop/Shell_Master25
	!	bash-3.2$ pwd
	!	/Users/agungor/Desktop/Shell_Master25
	
	*	diğer komutlar fork açılarak execve ile çalışılmalı --> kriktik olarak fork yeni bir process olduğu için "içide bir free sistemi çağrılmalıdır."

	* PATH araması yapılmalı



	* ENV tekrardan double pointer noktasına geri çekilmeli	---> name=value ikilisi sağlanmaz ise eklenmemeli 
	
 */

static void	prepare_execve_args(t_minishell	*mini)
{
	bool	flag;
	int		i;
	int		j;
	t_cmd	*cmd;
	t_token	*token;

	cmd = mini->first_command;
	token = mini->first_cmd;
	while(token)
	{
		j = -1;
		flag = true;
		while(token && token->type != PIPE)
		{
			if (token->type == BUILTIN)
				flag = false;
			else if ((token->type == CMD || token->type == WORD) && flag)
				cmd->str[++j] = token->str; //* burası line içerisindeki yakalanmış olan ilk cmd nin tutulup execve_str[0][0] ifadesine atanmasıdır. daha sonradan da soldaki en başa atmamız gerekmektedir.
			token = token->next;
		}
		if (token)			
			token = token->next;
		if (cmd)
			cmd = cmd->next;
	}



	i = 1;
	t_cmd	*temp = mini->first_command;
	while (temp)
	{
		j = -1;
		printf("\n");
		printf("%d", i++);
		printf("\n");
		while (/* i < mini->cmd_count &&  */temp->str[++j])
		{
			printf("%s\n", temp->str[j]);
		}
		temp = temp->next;
	}
}

static void  allocate_execve_cmd(t_minishell *mini)
{
	bool	flag;
	int		argc;
	t_cmd	*cmd;
	t_token	*token;
	
	token = mini->first_cmd;
	cmd = mini->first_command;
	while (token)
	{
		argc = 0;
		flag = true;
		while (token && token->type != PIPE)
		{
			if (token->type == BUILTIN)
				flag = false;
			else if ((token->type == CMD || token->type == WORD) && flag)
				argc++;
			token = token->next;
		}
		if (argc)
			cmd->str = s_malloc(mini, argc + 1, sizeof(char **));
		if (cmd)
			cmd = cmd->next;
		if (token)
			token = token->next;
	}	
}

void	prepare_executor(t_minishell *mini)
{
	//write(1, "PREPARE_EXECUTOR_START\n", 24);
	
	
	if(mini->cmd_count > 0)
	{	
		allocate_execve_cmd(mini);
		prepare_execve_args(mini);
		//* fork üzerinden çalışacak execve
	}
//!	check_command_with_access(mini);
}
